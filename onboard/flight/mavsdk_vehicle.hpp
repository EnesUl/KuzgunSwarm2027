// onboard/flight/mavsdk_vehicle.hpp
//
// NE YAPAR
//   Vehicle arayüzünün PX4 gerçeklemesinin arayüzü.
//
// NASIL YAPAR
//   MAVSDK nesnelerinin ömrü bu sınıftadır; hepsi mavsdk_vehicle.cpp içindeki Impl'de
//   tutulur, böylece bu başlığı kullanan dosyalar MAVSDK başlıklarını görmez. Impl'de Mavsdk
//   üyesi System ve eklentilerden önce tanımlanır ki en son yok edilsin (v4 aksi durumda
//   programı sonlandırır).
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/flight/mavsdk_vehicle.cpp
//   Kullandığı:
//     - onboard/flight/vehicle.hpp
//   Onu kullanan:
//     - onboard/apps/flight_main.cpp
//     - tools/preflight_check.cpp

#pragma once

#include <memory>
#include <string>

#include "onboard/flight/vehicle.hpp"

namespace kuzgun {

struct MavsdkVehicleOptions {
    // SITL: "udpin://0.0.0.0:14540". Pi'de Pixhawk TELEM2: "serial:///dev/serial0:921600".
    std::string connection_url{"udpin://0.0.0.0:14540"};
    // Bu İHA'nın PX4 yerel sıfır noktasının ortak NED'deki yeri (common/geo.hpp, commonToLocal).
    Vec3 local_origin;
    double connect_timeout_s{20.0};
    double ready_timeout_s{60.0};   // GPS ve EKF'nin hazır olmasını bekleme süresi
    double telemetry_rate_hz{20.0};
};

class MavsdkVehicle : public Vehicle {
public:
    explicit MavsdkVehicle(MavsdkVehicleOptions options);
    ~MavsdkVehicle() override;

    MavsdkVehicle(const MavsdkVehicle&) = delete;
    MavsdkVehicle& operator=(const MavsdkVehicle&) = delete;

    // Pixhawk'ı bulur, telemetriye abone olur, uçuşa hazır olmasını (health_all_ok) bekler.
    bool connect() override;
    bool arm() override;
    bool disarm() override;
    // Henüz setpoint gönderilmediyse bulunduğu yeri tutan bir setpoint kendisi gönderir.
    bool startOffboard() override;
    bool stopOffboard() override;
    bool land() override;

    bool setPosition(const Vec3& target, double yaw_deg) override;
    bool setVelocity(const Vec3& velocity, double yaw_deg) override;

    Telemetry telemetry() const override;

    // İlk telemetri paketi gelmiş mi.
    bool hasTelemetry() const;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

}  // namespace kuzgun