// onboard/swarm/swarm_comm.hpp
//
// NE YAPAR
//   Durum ve olay yayınlama, gelen mesajları teslim etme arayüzü.
//
// NASIL YAPAR
//   Link üzerinde çalışır; periyodik durum mesajı ile kaybolmaması gereken olay mesajı
//   ayrıdır.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/swarm/swarm_comm.cpp
//   Kullandığı:
//     - common/config.hpp
//     - common/link.hpp
//     - common/messages.hpp
//   Onu kullanan:
//     - onboard/core/drone_node.cpp

#pragma once

#include <cstdint>
#include <functional>
#include <memory>

#include "common/config.hpp"
#include "common/link.hpp"
#include "common/messages.hpp"

namespace kuzgun {

struct SwarmCommStats {
    std::uint64_t sent{0};               // gönderilen paket, tekrarlar dahil
    std::uint64_t delivered{0};          // handler'a verilen mesaj
    std::uint64_t dropped_invalid{0};    // bozuk, farklı sürüm, bilinmeyen tür
    std::uint64_t dropped_foreign{0};    // başka takımın paketi
    std::uint64_t dropped_duplicate{0};  // daha önce görülmüş (gönderen, seq) ya da kendi paketi
};

// Bir İHA'nın sürü ağı ucu. İHA'lar ve YKİ arasındaki bütün trafik buradan geçer; YKİ komutları
// ve joystick mesajları da handler'a gelir (gönderen kGcsId). Görüntü süreciyle olan yerel
// bağlantı bunu kullanmaz.
//
// Üç gönderme yolu vardır:
//   publish:   periyodik durum (DroneState, StructureState). Türün son değeri saklanır,
//              state_rate_hz hızında yayınlanır; kaybolan paketin yerine bir sonraki gelir.
//   sendEvent: kaybolmaması gereken olay (QR içeriği, onay, renkli alan). Aynı seq ile
//              event_repeat_count kez gönderilir; alıcı tekrarları eler.
//   sendOnce:  tek sefer, tekrarsız.
//
// Zaman çağırandan gelir (simülasyonda sanal zaman). Tek iş parçacığından kullanılır.
class SwarmComm {
public:
    using MessageHandler = std::function<void(const Message& msg, double now_s)>;

    // link'in ömrü SwarmComm'unkinden uzun olmalı. team_id mission.jsonc'den gelir; başka
    // takımın paketleri atılır.
    SwarmComm(Link& link, DroneId self, TeamId team_id, const NetworkConfig& network);
    ~SwarmComm();

    SwarmComm(const SwarmComm&) = delete;
    SwarmComm& operator=(const SwarmComm&) = delete;

    // Geçerli her gelen mesaj için; tick() içinden çağrılır.
    void setHandler(MessageHandler handler);

    void publish(const Payload& payload);
    void sendEvent(const Payload& payload, double now_s);  // ilk kopya hemen gider
    void sendOnce(const Payload& payload);

    // Link'teki paketleri çözer; çözülemeyen, başka takımın, kendi gönderdiği ve daha önce
    // görülmüş (gönderen, seq) paketleri atar, kalanları handler'a verir. Sonra zamanı gelen
    // periyodik mesajları ve olay tekrarlarını gönderir. Döngünün her adımında çağrılır.
    void tick(double now_s);

    const SwarmCommStats& stats() const;

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

}  // namespace kuzgun
