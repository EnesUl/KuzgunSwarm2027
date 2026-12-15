// common/types.hpp
//
// NE YAPAR
//   Projenin ortak tipleri: İHA kimliği, 3B vektör, GPS noktası, poz, formasyon türü, görev
//   aşaması, renk.
//
// NASIL YAPAR
//   Yalnızca başlık dosyası; düz struct ve enum class. Birimler sabittir: metre, saniye,
//   derece; yerel eksenler NED (kuzey, doğu, aşağı). Başka proje dosyasına bağımlı değildir.
//
// İLİŞKİLİ DOSYALAR
//   Onu kullanan:
//     - common/config.hpp
//     - common/geo.hpp
//     - common/logger.hpp
//     - common/messages.hpp
//     - common/qr_mission.hpp
//     - onboard/flight/vehicle.hpp
//     - onboard/formation/shapes.hpp
//     - onboard/formation/slot_assignment.hpp
//     - onboard/formation/virtual_structure.hpp
//     - onboard/safety/limits.hpp
//     - onboard/swarm/world_model.hpp
//     - onboard/vision/geolocation.hpp
#pragma once

#include <cmath>
#include <cstdint>

namespace kuzgun {

using DroneId = std::uint8_t;

struct Vec3 {
    // its down , if down positive
    double north{0.0};
    double east{0.0};
    double down{0.0};

    Vec3 operator+(const Vec3& o) const {
        return {north + o.north, east + o.east, down + o.down};
    }

    Vec3 operator-(const Vec3& o) const {
        return {north - o.north, east - o.east, down - o.down};
    }

    Vec3 operator*(double k) const {
        return {north * k, east * k, down * k};
    }

    double norm() const {
        return std::sqrt(north * north + east * east + down * down);
    }
};

struct GeoPoint {
    double lat_deg{0.0};
    double lon_deg{0.0};
    double alt_m{0.0}; //deniz seviyesi
};

struct Attitude {
    double roll_deg{0.0};
    double pitch_deg{0.0};
    double yaw_deg{0.0}; // 0 = kuzey, saat yönü
};

struct Pose {
    Vec3 position;
    Attitude attitude;
};

enum class FormationType { Arrowhead, V, Line };

enum class MissionPhase {
    Idle,
    Takeoff,
    Rotate,
    Transit,
    ReadQr,
    ExecuteTask,
    Swap,
    ReturnHome,
    Land,
    Done,
};

enum class ZoneColor { Red, Blue };

}  // namespace kuzgun

