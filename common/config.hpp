// common/config.hpp
//
// NE YAPAR
//   config/ altındaki ayarların tipli karşılıkları ve yükleme fonksiyonları.
//
// NASIL YAPAR
//   Her ayar dosyası için bir struct: görev, formasyon, güvenlik, ağ, görüntü ve İHA ayarı.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: common/config.cpp
//   Kullandığı:
//     - common/types.hpp
//   Onu kullanan:
//     - common/udp_link.cpp
//     - gcs/main.cpp
//     - onboard/apps/flight_main.cpp
//     - onboard/apps/vision_main.cpp
//     - onboard/core/drone_node.hpp
//     - onboard/formation/virtual_structure.cpp
//     - onboard/mission/dynamic_swarm.cpp
//     - onboard/mission/semi_auto.cpp
//     - onboard/safety/collision_avoidance.cpp
//     - onboard/safety/failsafe.cpp
//     - onboard/safety/limits.hpp
//     - onboard/swarm/swarm_comm.hpp
//     - onboard/vision/camera.cpp
//     - onboard/vision/color_zone_detector.cpp
//     - onboard/vision/geolocation.cpp
//     - onboard/vision/qr_detector.cpp
//     - sim/swarm_sim.cpp
//     - tools/preflight_check.cpp

#pragma once

#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

#include "common/types.hpp"

namespace kuzgun {

// Okunamayan dosya, eksik veya yanlış tipte alan, mantıksız değer. Mesaj dosyayı, alanı ve
// nedeni söyler, ör. "safety.jsonc: min_altitude_m = 8, en az 10 olmalı". Program bu hatayla
// başlamaz; varsayılan değerle devam edilmez.
class ConfigError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// Struct'lardaki başlangıç değerleri yalnızca testler içindir: yükleyici her alanı dosyada
// ister.

// ---------------------------------------------------------------------------------------------
// config/mission.jsonc: görev öncesi bilinenler
// ---------------------------------------------------------------------------------------------

struct QrPoint {
    int number{0};
    GeoPoint position;  // alt_m kullanılmaz
};

struct MissionConfig {
    std::uint32_t team_id{0};  // messages.hpp'deki TeamId; başka takımın paketleri atılır
    int drone_count{0};
    GeoPoint origin;           // ortak NED çerçevesinin sıfır noktası
    GeoPoint home;             // dönüş ve iniş yeri
    std::vector<QrPoint> qr_points;
    double takeoff_altitude_m{0.0};  // yerden yükseklik, yukarı +
    FormationType initial_formation{FormationType::Arrowhead};
    double initial_spacing_m{0.0};
};

// ---------------------------------------------------------------------------------------------
// config/formation.jsonc: hareketin yumuşaklığı ve 'yerinde' sayılma
// ---------------------------------------------------------------------------------------------

// Hız ve dönme sınırları virtual_structure.hpp'deki StructureLimits ile aynı adlardadır.
struct FormationConfig {
    double max_speed_mps{0.0};         // yatay
    double max_climb_mps{0.0};         // dikey
    double max_accel_mps2{0.0};
    double max_yaw_rate_dps{0.0};
    double max_tilt_rate_dps{0.0};     // pitch ve roll
    double formation_change_s{0.0};    // yeni formasyona geçiş süresi
    double position_tolerance_m{0.0};  // slotuna bu kadar yakın İHA 'yerinde' sayılır
    double angle_tolerance_deg{0.0};
    double ack_timeout_s{0.0};         // bariyerde onay bekleme süresi
};

// ---------------------------------------------------------------------------------------------
// config/safety.jsonc: güvenlik sınırları
// ---------------------------------------------------------------------------------------------

struct SafetyConfig {
    double min_separation_m{0.0};    // iki İHA arası asgari mesafe
    double min_altitude_m{0.0};      // irtifa tabanı, yerden; şartname: en az 10 m
    double max_altitude_m{0.0};      // irtifa tavanı, yerden
    std::vector<GeoPoint> geofence;  // çokgenin köşeleri sırayla; alt_m kullanılmaz
    double neighbor_timeout_s{0.0};  // bu süre haber gelmeyen İHA kayıp sayılır
    double battery_min_percent{0.0};  // bunun altında failsafe iniş ister
};

// ---------------------------------------------------------------------------------------------
// config/network.jsonc: ağ
// ---------------------------------------------------------------------------------------------

struct NetworkConfig {
    std::string broadcast_address;   // sürü ağının yayın adresi, ör. 192.168.1.255
    std::uint16_t swarm_port{0};     // İHA'ların dinlediği port
    std::uint16_t gcs_port{0};       // YKİ'nin dinlediği port
    std::uint16_t vision_port{0};    // görüntü sürecinin dinlediği yerel port (127.0.0.1)
    std::uint16_t flight_port{0};    // uçuş sürecinin görüntüden dinlediği yerel port
    double state_rate_hz{0.0};       // durum yayın hızı
    int event_repeat_count{0};       // bir olay kaç kez gönderilir
    double event_repeat_interval_s{0.0};  // olay tekrarları arası süre
};

// ---------------------------------------------------------------------------------------------
// config/vision.jsonc: kamera ve algılama
// ---------------------------------------------------------------------------------------------

// OpenCV HSV ölçeği: h 0-179, s ve v 0-255.
struct HsvRange {
    int h_min{0}, h_max{0};
    int s_min{0}, s_max{0};
    int v_min{0}, v_max{0};
};

struct VisionConfig {
    int capture_width{0}, capture_height{0};  // kameradan alınan
    int process_width{0}, process_height{0};  // renk tespitinde küçültülmüş
    std::string gstreamer_pipeline;
    double fx{0.0}, fy{0.0}, cx{0.0}, cy{0.0};  // kalibrasyon, piksel
    std::vector<double> distortion;           // OpenCV sırası: k1, k2, p1, p2, k3
    Attitude camera_mount;                    // kameranın gövdeye göre açısı, derece
    std::vector<HsvRange> red;   // kırmızı tonu 0 ve 180'de sarar; iki aralık olabilir
    std::vector<HsvRange> blue;
    double qr_crop_margin{0.0};  // QR kutusunun çevresine bırakılan pay, kutu boyuna oran
};

// ---------------------------------------------------------------------------------------------
// config/drone.jsonc: her İHA'da farklı olan tek dosya
// ---------------------------------------------------------------------------------------------

struct DroneConfig {
    DroneId drone_id{0};  // 1'den başlar; 0 YKİ'nindir
    std::string px4_url;  // serial:///dev/serial0:921600 veya udpin://0.0.0.0:14540
};

// ---------------------------------------------------------------------------------------------
// Yükleme
// ---------------------------------------------------------------------------------------------

// Tek dosya okur ve kendi içinde doğrular. Hata varsa ConfigError fırlatır.
MissionConfig loadMissionConfig(const std::string& path);
FormationConfig loadFormationConfig(const std::string& path);
SafetyConfig loadSafetyConfig(const std::string& path);
NetworkConfig loadNetworkConfig(const std::string& path);
VisionConfig loadVisionConfig(const std::string& path);
DroneConfig loadDroneConfig(const std::string& path);

struct Config {
    MissionConfig mission;
    FormationConfig formation;
    SafetyConfig safety;
    NetworkConfig network;
    VisionConfig vision;
    DroneConfig drone;
};

// config_dir'deki beş ortak dosyayı (mission, formation, safety, network, vision .jsonc) ve
// drone_file'ı okur; drone_file boşsa İHA ayarı atlanır (YKİ). Dosyalar arası tutarlılığı da
// denetler: drone_id 1..drone_count, kalkış irtifası güvenlik sınırları içinde, başlangıç
// aralığı asgari mesafeden büyük. Hata varsa ConfigError fırlatır.
Config loadConfig(const std::string& config_dir, const std::string& drone_file = "");

}  // namespace kuzgun
