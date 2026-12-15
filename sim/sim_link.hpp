// sim/sim_link.hpp
//
// NE YAPAR
//   Link arayüzünün simülasyon gerçeklemesinin arayüzü.
//
// NASIL YAPAR
//   Aynı süreçteki İHA'lar arasında mesaj taşır.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: sim/sim_link.cpp
//   Kullandığı:
//     - common/link.hpp
//   Onu kullanan:
//     - sim/swarm_sim.cpp
//     - tests/test_mission_flow.cpp
//     - tests/test_sim.cpp

#pragma once

#include <cstdint>
#include <map>
#include <memory>
#include <random>
#include <utility>
#include <vector>

#include "common/link.hpp"

namespace kuzgun {

class SimNetwork;

// SimNetwork'e bağlı bir uç. Gönderdiği paket, UDP yayınındaki gibi ağdaki bütün açık uçlara
// gider (echo_to_sender açıksa kendisine de). Uç ağdan önce yok edilmelidir; ağ önce giderse uç
// sessizce kapanır.
class SimLink : public Link {
public:
    ~SimLink() override;

    SimLink(const SimLink&) = delete;
    SimLink& operator=(const SimLink&) = delete;

    bool send(const Bytes& packet) override;  // kapalı uçta veya kMaxPacketSize üstünde false
    void setReceiveHandler(ReceiveHandler handler) override;
    int poll() override;  // ağ saatine göre zamanı gelmiş paketleri teslim eder

    // Kapalı uç gönderemez, paket alamaz, bekleyen paketleri de kaybolur. İHA düşmesi ve YKİ
    // bağlantısının kesilmesi senaryoları için.
    void setEnabled(bool enabled);
    bool enabled() const { return enabled_; }

private:
    friend class SimNetwork;
    explicit SimLink(SimNetwork* network);

    // Teslim sırası: önce varış zamanı, eşitse gönderiliş sırası.
    using Key = std::pair<double, std::uint64_t>;

    SimNetwork* network_;
    bool enabled_{true};
    ReceiveHandler handler_;
    std::map<Key, Bytes> inbox_;
};

struct SimNetworkParams {
    double loss_rate{0.0};       // 0-1; her alıcı için ayrı kura (%20 kayıp testi: 0.2)
    double duplicate_rate{0.0};  // 0-1; paketin ikinci kez gelme olasılığı
    double min_latency_s{0.0};
    double max_latency_s{0.0};   // gecikme bu aralıkta düzgün dağılır; aralık varsa sıra değişir
    bool echo_to_sender{true};   // UDP yayınında gönderen kendi paketini de alır
};

struct SimNetworkStats {
    std::uint64_t sent{0};        // kabul edilen send() çağrısı
    std::uint64_t queued{0};      // alıcı kuyruğuna giren kopya
    std::uint64_t delivered{0};   // handler'a verilen kopya
    std::uint64_t lost{0};        // rastgele kayıp
    std::uint64_t duplicated{0};
    std::uint64_t dropped{0};     // kapalı uca giden ya da kapalı uçta bekleyen kopya
    std::uint64_t rejected{0};    // kapalı uçtan ya da fazla büyük olduğu için gönderilemeyen
};

// Bellek içi ağ: tek süreçte koşan İHA'lar ve YKİ aynı ağa bağlanır. Görüntü süreciyle uçuş
// süreci arasındaki yerel bağlantı için ayrı bir ağ kurulur. Tek iş parçacığından kullanılır.
// Rastgelelik verilen tohumla belirlenir.
class SimNetwork {
public:
    explicit SimNetwork(const SimNetworkParams& params = SimNetworkParams(), unsigned seed = 1);
    ~SimNetwork();

    SimNetwork(const SimNetwork&) = delete;
    SimNetwork& operator=(const SimNetwork&) = delete;

    std::unique_ptr<SimLink> createLink();

    void setParams(const SimNetworkParams& params) { params_ = params; }
    const SimNetworkParams& params() const { return params_; }

    // Ağın saati; gecikmeli paketler buna göre teslim edilir. Simülasyon her adımda çağırır.
    // Gecikme sıfırsa çağırmak gerekmez.
    void setTime(double now_s) { now_s_ = now_s; }
    double time() const { return now_s_; }

    const SimNetworkStats& stats() const { return stats_; }

private:
    friend class SimLink;
    void broadcast(const SimLink* from, const Bytes& packet);
    void detach(SimLink* link);
    double randomLatency();

    SimNetworkParams params_;
    std::mt19937 rng_;
    double now_s_{0.0};
    std::uint64_t next_order_{0};
    std::vector<SimLink*> links_;
    SimNetworkStats stats_;
};

}  // namespace kuzgun
