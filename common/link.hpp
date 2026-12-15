// common/link.hpp
//
// NE YAPAR
//   Mesaj gönderip alan bağlantı için soyut arayüz.
//
// NASIL YAPAR
//   Bayt gönderme ve alma geri çağrısı. Gerçek uçuşta UDP, simülasyonda bellek içi bağlantı
//   aynı arayüzü uygular; üst katman farkı bilmez.
//
// İLİŞKİLİ DOSYALAR
//   Onu kullanan:
//     - common/messages.hpp
//     - common/udp_link.hpp
//     - gcs/command_sender.hpp
//     - gcs/swarm_model.hpp
//     - onboard/core/drone_node.hpp
//     - onboard/swarm/swarm_comm.hpp
//     - sim/sim_link.hpp

#pragma once

#include <cstdint>
#include <functional>
#include <vector>

namespace kuzgun {

using Bytes = std::vector<std::uint8_t>;

// Paket tabanlı, garantisiz bağlantı: bir send() karşı tarafta en fazla bir paket olarak çıkar,
// paket sınırı korunur. Paket kaybolabilir, sırası değişebilir, iki kez gelebilir; bunlarla
// üst katman (swarm_comm) uğraşır. Yayın bağlantısında gönderenin kendi paketi de geri
// gelebilir.
//
// İş parçacığı: gerçekleme paketleri arka planda toplayabilir, ama handler yalnızca poll()
// içinden, poll()'u çağıran iş parçacığında çağrılır. Böylece üst katman kilit kullanmaz.
class Link {
public:
    using ReceiveHandler = std::function<void(const Bytes& packet)>;

    virtual ~Link() = default;

    // Paketi bağlantının hedefine (yayın veya tekli) yollar. Paket gönderilemezse (soket
    // kapalı, paket çok büyük) false döner; true teslim edildiği anlamına gelmez.
    virtual bool send(const Bytes& packet) = 0;

    // Gelen her paket için çağrılacak fonksiyon. Öncekini değiştirir.
    virtual void setReceiveHandler(ReceiveHandler handler) = 0;

    // Bekleyen paketleri sırayla handler'a verir ve sayısını döner. Döngünün her adımında
    // çağrılır; beklemez.
    virtual int poll() = 0;
};

}  // namespace kuzgun
