// onboard/swarm/consensus.hpp
//
// NE YAPAR
//   Merkez olmadan eşzamanlılık sağlayan araçların arayüzü.
//
// NASIL YAPAR
//   'Herkes yerinde' bariyeri ve sanal yapı durumu için uzlaşma.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/swarm/consensus.cpp
//   Kullandığı:
//     - common/messages.hpp
//     - onboard/swarm/world_model.hpp
//   Onu kullanan:
//     - onboard/core/drone_node.cpp
//     - onboard/mission/dynamic_swarm.cpp
//     - onboard/mission/semi_auto.cpp

#pragma once

#include <cstdint>
#include <map>
#include <set>
#include <vector>

#include "common/messages.hpp"
#include "onboard/swarm/world_model.hpp"

namespace kuzgun {

// 'Herkes yerinde' bariyeri. Lider yoktur: her İHA kendi bariyerini tutar, aynı onayları
// gördüğü için aynı karara varır.
//
// Kullanım: adıma girince start(step). Kendi hedefine varınca ReadyAck{step} olayını yayınla
// ve ack(self, step). Gelen her ReadyAck için ack(). passed() true olunca sonraki adıma geç.
class Barrier {
public:
    // timeout_s: formation.jsonc'deki ack_timeout_s.
    explicit Barrier(double timeout_s);

    // step adımını beklemeye başlar. Önceki adımların onayları silinir; bu adıma ve sonrakilere
    // erken gelmiş onaylar korunur (komşu bu İHA'dan önce varmış olabilir).
    void start(std::uint16_t step, double now_s);

    // from İHA'sı step adımında yerinde. Geçmiş adımın onayı yok sayılır.
    void ack(DroneId from, std::uint16_t step);

    // Canlı bütün İHA'lar (kendisi dahil) bu adımı onayladı mı, ya da zaman aşımı doldu mu?
    // start() çağrılmadıysa false. Kayıp İHA beklenmez.
    bool passed(const WorldModel& world, double now_s) const;
    bool timedOut(double now_s) const;

    // Canlı olup bu adımı henüz onaylamayanlar; zaman aşımında görev ve failsafe buna bakar.
    std::vector<DroneId> missing(const WorldModel& world) const;

    std::uint16_t step() const { return step_; }

private:
    double timeout_s_;
    bool active_{false};
    std::uint16_t step_{0};
    double started_s_{0.0};
    std::map<std::uint16_t, std::set<DroneId>> acks_;  // adım -> onaylayan İHA'lar
};

// Sanal yapı uzlaşması. Her İHA kendi VirtualStructure'ını aynı komutlarla yürütür; kaybolan
// paket veya geç başlama yüzünden kestirimler ayrışabilir. pull(), yerel kestirimi canlı
// komşuların kestirimlerinin ortalamasına yumuşakça çeker; fark birikmez, lider veya YKİ
// gerekmez.
class StructureConsensus {
public:
    // gain_per_s: farkın saniyede kapanan oranı; çekme dt_s'ye göre üsteldir, dt'den bağımsız
    // aynı sonucu verir. max_age_s: bundan eski komşu kestirimi kullanılmaz.
    StructureConsensus(double gain_per_s, double max_age_s);

    // Komşudan gelen StructureState.
    void onRemote(DroneId from, const StructureState& state, double now_s);

    // Yerel kestirimi ortalamaya çekilmiş olarak döner. Ortalamaya yalnızca canlı, yeterince
    // taze ve yerelle aynı adımda, aynı formasyonda olan komşular ve yerelin kendisi katılır.
    // Merkez ve hız aritmetik, açılar dairesel ortalamayla birleşir; adım, formasyon ve aralık
    // değişmez. Uygun komşu yoksa local aynen döner.
    StructureState pull(const StructureState& local, const WorldModel& world, double now_s,
                        double dt_s) const;

    void clear();

private:
    struct Remote {
        StructureState state;
        double received_s{0.0};
    };

    double gain_per_s_;
    double max_age_s_;
    std::map<DroneId, Remote> remotes_;
};

// Açıların dairesel ortalaması, [-180, 180) aralığında. Boş listede 0. Zıt açılarda (ör. 0 ve
// 180) ortalama tanımsızdır; bu durumda ilk açı döner.
double circularMeanDeg(const std::vector<double>& angles_deg);

}  // namespace kuzgun
