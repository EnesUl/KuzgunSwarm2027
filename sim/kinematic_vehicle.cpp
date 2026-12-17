// sim/kinematic_vehicle.cpp
//
// NE YAPAR
//   Basit bir uçuş modeli yürütür.
//
// NASIL YAPAR
//   Hız ve ivme sınırlı nokta modeli; GPS gürültüsü, rüzgâr, arm ve iniş gecikmesi
//   eklenebilir. Konum modunda istenen hız hatayla orantılıdır; havaya göre hız bu hedefe ivme
//   sınırıyla yaklaşır, yere göre hıza rüzgâr eklenir. Kontrolcü rüzgârı birinci dereceden
//   kestirir ve çıkarır.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: sim/kinematic_vehicle.hpp
//   Kullandığı:
//     - common/geo.hpp

#include "sim/kinematic_vehicle.hpp"

#include <algorithm>
#include <cmath>

#include "common/geo.hpp"

namespace kuzgun {
namespace {

constexpr double kGroundEpsM = 0.05;  // bu yüksekliğin altı yerde sayılır
constexpr double kAirborneM = 0.3;    // bu yüksekliği geçince havada sayılır

double horizontalNorm(const Vec3& v) { return std::hypot(v.north, v.east); }

Vec3 limitVelocity(Vec3 v, const KinematicParams& p) {
    const double h = horizontalNorm(v);
    if (h > p.max_speed_mps) {
        const double k = p.max_speed_mps / h;
        v.north *= k;
        v.east *= k;
    }
    v.down = std::clamp(v.down, -p.max_climb_mps, p.max_descent_mps);
    return v;
}

// current'ı target'a en fazla max_step kadar yaklaştırır.
Vec3 approach(const Vec3& current, const Vec3& target, double max_step) {
    const Vec3 diff = target - current;
    const double n = diff.norm();
    if (n <= max_step || n == 0.0) return target;
    return current + diff * (max_step / n);
}

double approachAngle(double current_deg, double target_deg, double max_step_deg) {
    const double diff = wrapDeg(target_deg - current_deg);
    return wrapDeg(current_deg + std::clamp(diff, -max_step_deg, max_step_deg));
}

}  // namespace

KinematicVehicle::KinematicVehicle(const Vec3& start_position, double start_yaw_deg,
                                   const KinematicParams& params, unsigned seed)
    : params_(params),
      rng_(seed),
      ground_down_(start_position.down),
      position_(start_position),
      yaw_deg_(wrapDeg(start_yaw_deg)) {
    hold_position_ = position_;
    hold_yaw_deg_ = yaw_deg_;
    updateTelemetry();
}

bool KinematicVehicle::connect() {
    if (connection_lost_) return false;
    connected_ = true;
    return true;
}

bool KinematicVehicle::arm() {
    if (!usable()) return false;
    if (armed_) return true;
    armed_ = true;
    armed_at_s_ = time_s_;
    touched_down_at_s_ = -1.0;
    enterHold();
    telemetry_.armed = true;  // durum hemen görünsün; konum ölçümü step()'te yenilenir
    return true;
}

bool KinematicVehicle::disarm() {
    if (!usable() || in_air_) return false;  // PX4 havada disarm etmez
    armed_ = false;
    enterHold();
    telemetry_.armed = false;
    return true;
}

bool KinematicVehicle::startOffboard() {
    if (!usable() || setpoint_kind_ == SetpointKind::None) return false;
    if (time_s_ - setpoint_time_s_ > params_.offboard_timeout_s) return false;
    mode_ = Mode::Offboard;
    touched_down_at_s_ = -1.0;
    return true;
}

bool KinematicVehicle::stopOffboard() {
    if (!usable()) return false;
    if (mode_ == Mode::Offboard) enterHold();
    return true;
}

bool KinematicVehicle::land() {
    if (!usable() || !armed_) return false;
    if (mode_ != Mode::Land) {
        mode_ = Mode::Land;
        hold_position_ = position_;  // yatayda olduğu yere iner
        hold_yaw_deg_ = yaw_deg_;
        touched_down_at_s_ = -1.0;
    }
    return true;
}

bool KinematicVehicle::setPosition(const Vec3& target, double yaw_deg) {
    if (!usable()) return false;
    setpoint_kind_ = SetpointKind::Position;
    setpoint_ = target;
    setpoint_yaw_deg_ = wrapDeg(yaw_deg);
    setpoint_time_s_ = time_s_;
    return true;
}

bool KinematicVehicle::setVelocity(const Vec3& velocity, double yaw_deg) {
    if (!usable()) return false;
    setpoint_kind_ = SetpointKind::Velocity;
    setpoint_ = velocity;
    setpoint_yaw_deg_ = wrapDeg(yaw_deg);
    setpoint_time_s_ = time_s_;
    return true;
}

Telemetry KinematicVehicle::telemetry() const { return telemetry_; }

void KinematicVehicle::enterHold() {
    mode_ = Mode::Hold;
    hold_position_ = position_;
    hold_yaw_deg_ = yaw_deg_;
}

Vec3 KinematicVehicle::positionControl(const Vec3& target) const {
    return (target - position_) * params_.position_gain;
}

void KinematicVehicle::step(double dt_s) {
    if (dt_s <= 0.0) return;
    time_s_ += dt_s;

    // PX4 gibi: setpoint akışı kesilen offboard beklemeye düşer.
    if (mode_ == Mode::Offboard && time_s_ - setpoint_time_s_ > params_.offboard_timeout_s) {
        enterHold();
    }

    const bool motors_on = armed_ && time_s_ - armed_at_s_ >= params_.arm_delay_s;

    // Kontrolcünün istediği yere göre hız ve yön.
    Vec3 wanted;
    double wanted_yaw = yaw_deg_;
    if (motors_on) {
        switch (mode_) {
            case Mode::Offboard:
                wanted = setpoint_kind_ == SetpointKind::Position ? positionControl(setpoint_)
                                                                  : setpoint_;
                wanted_yaw = setpoint_yaw_deg_;
                break;
            case Mode::Hold:
                wanted = positionControl(hold_position_);
                wanted_yaw = hold_yaw_deg_;
                break;
            case Mode::Land:
                wanted = positionControl(hold_position_);
                wanted.down = params_.land_speed_mps;
                wanted_yaw = hold_yaw_deg_;
                break;
        }
        wanted = limitVelocity(wanted, params_);
    }

    const bool airborne = heightAboveGround() > kGroundEpsM;

    // Kontrolcü rüzgârı yalnızca havada hisseder ve yavaşça kestirir.
    if (motors_on && airborne && params_.wind_compensation_s > 0.0) {
        const double k = std::min(1.0, dt_s / params_.wind_compensation_s);
        wind_estimate_ = wind_estimate_ + (wind_ - wind_estimate_) * k;
    }

    const Vec3 air_target = motors_on ? wanted - wind_estimate_ : Vec3();
    air_velocity_ = approach(air_velocity_, air_target, params_.max_accel_mps2 * dt_s);
    velocity_ = airborne ? air_velocity_ + wind_ : air_velocity_;
    position_ = position_ + velocity_ * dt_s;

    // Yer: altına inilmez; yerde ve yükselmiyorsa kaymaz.
    if (heightAboveGround() <= kGroundEpsM && velocity_.down >= 0.0) {
        position_.down = ground_down_;
        velocity_ = Vec3();
        air_velocity_ = Vec3();
        wind_estimate_ = Vec3();
    }

    if (motors_on) {
        yaw_deg_ = approachAngle(yaw_deg_, wanted_yaw, params_.max_yaw_rate_dps * dt_s);
    }

    const double height = heightAboveGround();
    if (height > kAirborneM) {
        in_air_ = true;
    } else if (height <= kGroundEpsM) {
        in_air_ = false;
    }

    // İniş: yere değince bir süre bekleyip disarm.
    if (mode_ == Mode::Land && armed_ && !in_air_) {
        if (touched_down_at_s_ < 0.0) touched_down_at_s_ = time_s_;
        if (time_s_ - touched_down_at_s_ >= params_.land_disarm_delay_s) {
            armed_ = false;
            touched_down_at_s_ = -1.0;
            enterHold();
        }
    }

    if (in_air_) {
        battery_percent_ =
            std::max(0.0, battery_percent_ - params_.battery_drain_percent_per_s * dt_s);
    }

    if (!connection_lost_) updateTelemetry();
}

void KinematicVehicle::updateTelemetry() {
    Vec3 position = position_;
    Vec3 velocity = velocity_;
    if (params_.position_noise_m > 0.0) {
        std::normal_distribution<double> noise(0.0, params_.position_noise_m);
        position = position + Vec3{noise(rng_), noise(rng_), noise(rng_)};
    }
    if (params_.velocity_noise_mps > 0.0) {
        std::normal_distribution<double> noise(0.0, params_.velocity_noise_mps);
        velocity = velocity + Vec3{noise(rng_), noise(rng_), noise(rng_)};
    }
    telemetry_.pose.position = position;
    telemetry_.pose.attitude = Attitude{0.0, 0.0, yaw_deg_};
    telemetry_.velocity = velocity;
    telemetry_.armed = armed_;
    telemetry_.in_air = in_air_;
    telemetry_.battery_percent = battery_percent_;
}

}  // namespace kuzgun
