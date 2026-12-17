// onboard/flight/mavsdk_vehicle.cpp
//
// NE YAPAR
//   Pixhawk ile MAVLink üzerinden konuşur.
//
// NASIL YAPAR
//   MAVSDK 4.x (.hpp başlıkları): Action, Offboard ve Telemetry eklentileri. Gerçek
//   uçakta TELEM2 ile Pi UART, SITL'de UDP. Ortak NED hedefini PX4 yerel NED'ine çevirip
//   Offboard'a verir. MAVSDK geri çağrılarında yalnızca veri kopyalanır, bekleme yapılmaz.
//   Telemetri geri çağrıları ayrı iş parçacığında gelir; paylaşılan durum mutex ile korunur.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/flight/mavsdk_vehicle.hpp
//   Kullandığı:
//     - common/geo.hpp
//     - common/logger.hpp (henüz boş; şimdilik std::cerr)
//   Haberleştiği:
//     - px4/pixhawk248.params

#include "onboard/flight/mavsdk_vehicle.hpp"
#include <cmath>
#include <chrono>
#include <iostream>
#include <mutex>
#include <optional>
#include <thread>
#include <future> 

#include <mavsdk/mavsdk.hpp>
#include <mavsdk/plugins/action/action.hpp>
#include <mavsdk/plugins/offboard/offboard.hpp>
#include <mavsdk/plugins/telemetry/telemetry.hpp>

#include "common/geo.hpp"

namespace kuzgun {

namespace {

void logError(const char* what, int result_code) {
    std::cerr << "[mavsdk_vehicle] " << what << " başarısız (kod " << result_code << ")\n";
}

}  // namespace

struct MavsdkVehicle::Impl {
    explicit Impl(MavsdkVehicleOptions o)
        : options(std::move(o)),
          mavsdk(mavsdk::Mavsdk::Configuration(mavsdk::ComponentType::CompanionComputer)) {}

    // Yok edilme sırası üyelerin tersidir: önce abonelikler ve eklentiler, en son mavsdk.
    MavsdkVehicleOptions options;
    mavsdk::Mavsdk mavsdk;
    std::shared_ptr<mavsdk::System> system;
    std::unique_ptr<mavsdk::Action> action;
    std::unique_ptr<mavsdk::Offboard> offboard;
    std::unique_ptr<mavsdk::Telemetry> telemetry;

    mavsdk::Telemetry::PositionVelocityNedHandle pos_handle{};
    mavsdk::Telemetry::AttitudeEulerHandle att_handle{};
    mavsdk::Telemetry::ArmedHandle armed_handle{};
    mavsdk::Telemetry::InAirHandle in_air_handle{};
    mavsdk::Telemetry::BatteryHandle battery_handle{};
    bool subscribed{false};

    mutable std::mutex mutex;
    Telemetry state;               // ortak NED çerçevesinde
    Vec3 local_position;           // PX4 yerel çerçevesinde, son gelen
    bool have_position{false};
    bool have_attitude{false};
    bool setpoint_sent{false};

    void unsubscribe() {
        if (!subscribed || !telemetry) return;
        telemetry->unsubscribe_position_velocity_ned(pos_handle);
        telemetry->unsubscribe_attitude_euler(att_handle);
        telemetry->unsubscribe_armed(armed_handle);
        telemetry->unsubscribe_in_air(in_air_handle);
        telemetry->unsubscribe_battery(battery_handle);
        subscribed = false;
    }

    void subscribe() {
        pos_handle = telemetry->subscribe_position_velocity_ned(
            [this](mavsdk::Telemetry::PositionVelocityNed pv) {
                std::lock_guard<std::mutex> lock(mutex);
                local_position = {pv.position.north_m, pv.position.east_m, pv.position.down_m};
                state.pose.position = localToCommon(local_position, options.local_origin);
                state.velocity = {pv.velocity.north_m_s, pv.velocity.east_m_s,
                                  pv.velocity.down_m_s};
                have_position = true;
            });
        att_handle = telemetry->subscribe_attitude_euler(
            [this](mavsdk::Telemetry::EulerAngle e) {
                std::lock_guard<std::mutex> lock(mutex);
                state.pose.attitude = {e.roll_deg, e.pitch_deg, e.yaw_deg};
                have_attitude = true;
            });
        armed_handle = telemetry->subscribe_armed([this](bool armed) {
            std::lock_guard<std::mutex> lock(mutex);
            state.armed = armed;
        });
        in_air_handle = telemetry->subscribe_in_air([this](bool in_air) {
            std::lock_guard<std::mutex> lock(mutex);
            state.in_air = in_air;
        });
        battery_handle = telemetry->subscribe_battery([this](mavsdk::Telemetry::Battery b) {
            std::lock_guard<std::mutex> lock(mutex);
            // Bazı SITL modellerinde NaN gelir; 0 yazıp failsafe'i tetiklemeyelim.
            state.battery_percent = std::isnan(b.remaining_percent)
                                        ? 100.0
                                        : static_cast<double>(b.remaining_percent) * 100.0;
        });
        subscribed = true;
    }
};

MavsdkVehicle::MavsdkVehicle(MavsdkVehicleOptions options)
    : impl_(std::make_unique<Impl>(std::move(options))) {}

MavsdkVehicle::~MavsdkVehicle() {
    if (impl_) impl_->unsubscribe();
}

bool MavsdkVehicle::connect() {
    Impl& s = *impl_;

    const auto conn = s.mavsdk.add_any_connection(s.options.connection_url);
    if (conn != mavsdk::ConnectionResult::Success) {
        std::cerr << "[mavsdk_vehicle] bağlantı açılamadı: " << s.options.connection_url
                  << " (kod " << static_cast<int>(conn) << ")\n";
        return false;
    }
 std::shared_ptr<mavsdk::System> sys;
const auto t0 = std::chrono::steady_clock::now();
while (!sys) {
    for (auto& cand : s.mavsdk.systems()) {
        if (cand->is_connected()) { sys = cand; break; }
    }
    if (sys) break;
    if (std::chrono::steady_clock::now() - t0 >
        std::chrono::duration<double>(s.options.connect_timeout_s)) {
        std::cerr << "[mavsdk_vehicle] " << s.options.connect_timeout_s
                  << " sn içinde otopilot bulunamadı\n";
        return false;
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
}
s.system = sys;
    s.action = std::make_unique<mavsdk::Action>(s.system);
    s.offboard = std::make_unique<mavsdk::Offboard>(s.system);
    s.telemetry = std::make_unique<mavsdk::Telemetry>(s.system);

    const auto rate = s.telemetry->set_rate_position_velocity_ned(s.options.telemetry_rate_hz);
    if (rate != mavsdk::Telemetry::Result::Success) logError("telemetri hızı", static_cast<int>(rate));
    s.telemetry->set_rate_attitude_euler(s.options.telemetry_rate_hz);

    s.subscribe();

    // GPS kilidi ve EKF hazır olana kadar bekle; hazır olmadan arm komutu reddedilir.
    const auto deadline = std::chrono::steady_clock::now() +
                          std::chrono::duration<double>(s.options.ready_timeout_s);
    while (!s.telemetry->health_all_ok() || !hasTelemetry()) {
        if (std::chrono::steady_clock::now() > deadline) {
            std::cerr << "[mavsdk_vehicle] " << s.options.ready_timeout_s
                      << " sn içinde uçuşa hazır olmadı (health_all_ok)\n";
            return false;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
    return true;
}

bool MavsdkVehicle::arm() {
    if (!impl_->action) return false;
    const auto r = impl_->action->arm();
    if (r != mavsdk::Action::Result::Success) {
        logError("arm", static_cast<int>(r));
        return false;
    }
    return true;
}

bool MavsdkVehicle::disarm() {
    if (!impl_->action) return false;
    const auto r = impl_->action->disarm();
    if (r != mavsdk::Action::Result::Success) {
        logError("disarm", static_cast<int>(r));
        return false;
    }
    return true;
}

bool MavsdkVehicle::startOffboard() {
    if (!impl_->offboard) return false;
    bool sent;
    {
        std::lock_guard<std::mutex> lock(impl_->mutex);
        sent = impl_->setpoint_sent;
    }
    if (!sent) {
        // PX4 offboard moduna geçmeden önce setpoint akışı ister: bulunduğumuz yeri tut.
        const Telemetry t = telemetry();
        if (!setPosition(t.pose.position, t.pose.attitude.yaw_deg)) return false;
    }
    const auto r = impl_->offboard->start();
    if (r != mavsdk::Offboard::Result::Success) {
        logError("offboard start", static_cast<int>(r));
        return false;
    }
    return true;
}

bool MavsdkVehicle::stopOffboard() {
    if (!impl_->offboard) return false;
    const auto r = impl_->offboard->stop();
    if (r != mavsdk::Offboard::Result::Success) {
        logError("offboard stop", static_cast<int>(r));
        return false;
    }
    {
        std::lock_guard<std::mutex> lock(impl_->mutex);
        impl_->setpoint_sent = false;
    }
    return true;
}

bool MavsdkVehicle::land() {
    if (!impl_->action) return false;
    const auto r = impl_->action->land();
    if (r != mavsdk::Action::Result::Success) {
        logError("land", static_cast<int>(r));
        return false;
    }
    {
        std::lock_guard<std::mutex> lock(impl_->mutex);
        impl_->setpoint_sent = false;  // iniş komutu offboard'dan çıkarır
    }
    return true;
}

bool MavsdkVehicle::setPosition(const Vec3& target, double yaw_deg) {
    if (!impl_->offboard) return false;
    const Vec3 local = commonToLocal(target, impl_->options.local_origin);
    mavsdk::Offboard::PositionNedYaw sp{};
    sp.north_m = static_cast<float>(local.north);
    sp.east_m = static_cast<float>(local.east);
    sp.down_m = static_cast<float>(local.down);
    sp.yaw_deg = static_cast<float>(wrapDeg(yaw_deg));
    const auto r = impl_->offboard->set_position_ned(sp);
    if (r != mavsdk::Offboard::Result::Success) {
        logError("set_position_ned", static_cast<int>(r));
        return false;
    }
    std::lock_guard<std::mutex> lock(impl_->mutex);
    impl_->setpoint_sent = true;
    return true;
}

bool MavsdkVehicle::setVelocity(const Vec3& velocity, double yaw_deg) {
    if (!impl_->offboard) return false;
    // Hız vektörü yön olduğu için çerçeve kayması (local_origin) uygulanmaz.
    mavsdk::Offboard::VelocityNedYaw sp{};
    sp.north_m_s = static_cast<float>(velocity.north);
    sp.east_m_s = static_cast<float>(velocity.east);
    sp.down_m_s = static_cast<float>(velocity.down);
    sp.yaw_deg = static_cast<float>(wrapDeg(yaw_deg));
    const auto r = impl_->offboard->set_velocity_ned(sp);
    if (r != mavsdk::Offboard::Result::Success) {
        logError("set_velocity_ned", static_cast<int>(r));
        return false;
    }
    std::lock_guard<std::mutex> lock(impl_->mutex);
    impl_->setpoint_sent = true;
    return true;
}

Telemetry MavsdkVehicle::telemetry() const {
    std::lock_guard<std::mutex> lock(impl_->mutex);
    return impl_->state;
}

bool MavsdkVehicle::hasTelemetry() const {
    std::lock_guard<std::mutex> lock(impl_->mutex);
    return impl_->have_position && impl_->have_attitude;
}

}  // namespace kuzgun