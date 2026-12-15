// common/logger.hpp
//
// NE YAPAR
//   Uçuş kaydı yazma arayüzü.
//
// NASIL YAPAR
//   Durum, setpoint, görev olayı ve ölçüm kayıtları için tek fonksiyon ailesi.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: common/logger.cpp
//   Kullandığı:
//     - common/types.hpp
//   Onu kullanan:
//     - gcs/log_replay.hpp
//     - onboard/apps/flight_main.cpp
//     - onboard/core/drone_node.cpp
//     - onboard/flight/mavsdk_vehicle.cpp
//     - sim/swarm_sim.cpp

#pragma once

#include <memory>
#include <optional>
#include <string>

#include "common/types.hpp"

namespace kuzgun {

enum class LogKind { State, Setpoint, Event, Metric };

// Kayıt dosyasındaki bir satır. Her tür yalnızca kendi alanlarını doldurur:
//   State:    position, velocity, yaw_deg, phase
//   Setpoint: position, yaw_deg
//   Event:    name, text
//   Metric:   name, value
struct LogRecord {
    double time_s{0.0};
    LogKind kind{LogKind::Event};
    DroneId drone{0};
    Vec3 position;  // ortak NED
    Vec3 velocity;
    double yaw_deg{0.0};
    MissionPhase phase{MissionPhase::Idle};
    std::string name;
    std::string text;
    double value{0.0};
};

// Ölçüt adları. Kayıt oynatma ve swarm_sim raporu bu adlarla arar; yazan ve okuyan aynı adı
// kullansın diye burada.
namespace metrics {
constexpr const char* kMinSeparation = "min_separation_m";     // en yakın İHA'ya uzaklık
constexpr const char* kFormationError = "formation_error_m";   // slot hedefinden sapma
constexpr const char* kQrReadTime = "qr_read_time_s";          // QR'a varıştan çözülmeye
constexpr const char* kLandingError = "landing_error_m";       // home'a göre iniş hatası
}  // namespace metrics

// Bir İHA'nın uçuş kaydı. Fonksiyonlar satırı kuyruğa koyup hemen döner; diske ayrı iş
// parçacığı yazar, uçuş döngüsü diski beklemez. Zaman çağırandan gelir (simülasyonda sanal
// zaman). Kopyalanamaz.
class Logger {
public:
    explicit Logger(DroneId drone);
    ~Logger();  // close() çağırır

    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    // Dosyayı açar (varsa üzerine yazmaz, sona ekler). Açılamazsa false; açık değilken gelen
    // kayıtlar atılır, program durmaz.
    bool open(const std::string& path);

    // Kuyruktakileri yazıp dosyayı kapatır.
    void close();

    bool isOpen() const;

    void state(double time_s, const Vec3& position, const Vec3& velocity, double yaw_deg,
               MissionPhase phase);
    void setpoint(double time_s, const Vec3& position, double yaw_deg);
    void event(double time_s, const std::string& name, const std::string& text = "");
    void metric(double time_s, const std::string& name, double value);

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

// Kayıt dosyası metindir, her kayıt bir satırdır. Bu fonksiyon Logger'ın yazdığı satırı geri
// çözer; tanınmayan satırda nullopt döner. Kayıt oynatma bunu kullanır.
std::optional<LogRecord> parseLogLine(const std::string& line);

}  // namespace kuzgun
