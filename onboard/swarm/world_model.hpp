// onboard/swarm/world_model.hpp
//
// NE YAPAR
//   Sürü hakkında bilinen her şeyin tablosu.
//
// NASIL YAPAR
//   Komşuların son durumu, canlı İHA listesi, tespit edilen renkli alanlar, son okunan QR.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/swarm/world_model.cpp
//   Kullandığı:
//     - common/types.hpp
//     - common/messages.hpp
//   Onu kullanan:
//     - onboard/core/drone_node.cpp
//     - onboard/mission/detach_rejoin.hpp
//     - onboard/mission/dynamic_swarm.cpp
//     - onboard/safety/collision_avoidance.hpp
//     - onboard/safety/failsafe.hpp
//     - onboard/swarm/consensus.hpp

#pragma once

#include <map>
#include <optional>
#include <string>
#include <vector>

#include "common/messages.hpp"
#include "common/types.hpp"

namespace kuzgun {

// Bir İHA hakkında bilinen son durum.
struct DroneRecord {
    DroneId id{0};
    DroneState state;
    double received_s{0.0};  // son durumun alındığı an, yerel saatle
    bool alive{false};
};

// Aynı renkteki tespitlerin birleşmiş hâli.
struct ZoneEstimate {
    ZoneColor color{ZoneColor::Red};
    Vec3 center;             // ortak NED
    double radius_m{0.0};
    int samples{0};          // birleştirilen tespit sayısı
    double updated_s{0.0};   // son tespitin alındığı an
};

struct QrRecord {
    std::string text;        // QR'dan çözülen ham metin; ayrıştırması qr_mission'da
    DroneId reader{0};       // okuyan İHA
    double received_s{0.0};
};

// Her İHA kendi tablosunu tutar; merkezi bir tablo yoktur. Bütün zamanlar yerel saattir (now_s:
// paketin alındığı an; simülasyonda sanal zaman). Gönderenin saati kullanılmaz, çünkü Pi
// saatleri eşit olmayabilir.
class WorldModel {
public:
    // neighbor_timeout_s: bu süre durum gelmeyen İHA kayıp sayılır (safety.jsonc).
    WorldModel(DroneId self, double neighbor_timeout_s);

    DroneId self() const { return self_; }

    // Bu İHA'nın kendi durumu. Kendisi de tabloda yer alır ve hiçbir zaman kayıp sayılmaz.
    void updateSelf(const DroneState& state, double now_s);

    // Gelen mesajlar. Kayıp sayılan İHA'dan yeniden durum gelirse yeniden canlı olur.
    void onDroneState(DroneId sender, const DroneState& state, double now_s);
    void onZoneDetection(DroneId sender, ZoneColor color, const Vec3& center, double radius_m,
                         double now_s);
    void onQrText(DroneId reader, const std::string& text, double now_s);

    // Süresi dolan İHA'ları kayıp işaretler ve bu çağrıda yeni kaybolanları döner. Döngünün her
    // adımında çağrılır.
    std::vector<DroneId> update(double now_s);

    bool isAlive(DroneId id) const;  // tanınmayan ID için false
    std::vector<DroneId> aliveIds() const;        // kendisi dahil, küçükten büyüğe
    std::vector<DroneRecord> neighbors() const;   // kendisi hariç canlılar, ID sırasıyla
    std::optional<DroneRecord> drone(DroneId id) const;  // kayıplar dahil

    std::optional<ZoneEstimate> zone(ZoneColor color) const;
    std::optional<QrRecord> lastQr() const;

    // Yeni QR bölgesine geçerken eski renkli alan tespitlerini siler.
    void clearZones();

private:
    DroneId self_;
    double neighbor_timeout_s_;
    std::map<DroneId, DroneRecord> drones_;
    std::map<ZoneColor, ZoneEstimate> zones_;
    std::optional<QrRecord> last_qr_;
};

}  // namespace kuzgun
