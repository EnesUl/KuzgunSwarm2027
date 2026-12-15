// onboard/flight/vehicle.hpp
//
// NE YAPAR
//   Uçuş kontrolcüsü için soyut arayüz.
//
// NASIL YAPAR
//   Bağlanma, arm/disarm, offboard başlatma ve durdurma, konum ve hız setpoint'i, iniş,
//   telemetri (konum, tutum, iniş durumu, batarya). Üst katman MAVSDK'yı görmez; kinematik
//   simülasyon da bunu uygular.
//
// İLİŞKİLİ DOSYALAR
//   Kullandığı:
//     - common/types.hpp
//   Onu kullanan:
//     - onboard/core/drone_node.hpp
//     - onboard/flight/mavsdk_vehicle.hpp
//     - onboard/mission/detach_rejoin.hpp
//     - sim/kinematic_vehicle.hpp

#pragma once

#include "common/types.hpp"

namespace kuzgun {

struct Telemetry {
    Pose pose;        // ortak NED çerçevesinde
    Vec3 velocity;    // m/s
    bool armed{false};
    bool in_air{false};
    double battery_percent{0.0};  // 0-100
};

// Konum ve hızlar sürünün ortak NED çerçevesindedir; PX4 yerel çerçevesine
// çevirmek gerçekleyen sınıfın işidir. Komutlar başarısız olursa false döner.
class Vehicle {
public:
    virtual ~Vehicle() = default;

    virtual bool connect() = 0;
    virtual bool arm() = 0;
    virtual bool disarm() = 0;
    virtual bool startOffboard() = 0;  // önce en az bir setpoint gönderilmiş olmalı
    virtual bool stopOffboard() = 0;
    virtual bool land() = 0;

    virtual bool setPosition(const Vec3& target, double yaw_deg) = 0;
    virtual bool setVelocity(const Vec3& velocity, double yaw_deg) = 0;

    virtual Telemetry telemetry() const = 0;
};

}  // namespace kuzgun
