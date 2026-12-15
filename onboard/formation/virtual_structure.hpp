// onboard/formation/virtual_structure.hpp
//
// NE YAPAR
//   Formasyonu tek bir sanal gövde gibi hareket ettiren modelin arayüzü.
//
// NASIL YAPAR
//   Durum: merkez c, yön psi, pitch theta, roll phi. Komutlar: git, dön, eğil, irtifa
//   değiştir, hız ver.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/formation/virtual_structure.cpp
//   Kullandığı:
//     - common/types.hpp
//     - onboard/formation/shapes.hpp
//   Onu kullanan:
//     - onboard/core/drone_node.cpp
//     - onboard/mission/detach_rejoin.cpp
//     - onboard/mission/dynamic_swarm.cpp
//     - onboard/mission/semi_auto.cpp
//     - tests/test_formation.cpp

#pragma once

#include <vector>

#include "common/types.hpp"

namespace kuzgun {

struct StructureLimits {
    double max_speed_mps{2.0};        // yatay hız sınırı
    double max_climb_mps{1.0};        // dikey hız sınırı
    double max_accel_mps2{1.0};       // merkezin ivme sınırı
    double max_yaw_rate_dps{20.0};    // dönme hızı sınırı
    double max_tilt_rate_dps{10.0};   // pitch ve roll değişim hızı sınırı
    double formation_change_s{5.0};   // yeni formasyona geçiş süresi
};

// Formasyonu tek bir sert gövde gibi hareket ettiren model.
// Slot konumu: p_i = c + Rz(yaw) Ry(pitch) Rx(roll) d_i  (c merkez, d_i formasyon ofseti).
// Konumlar ortak NED'dedir. Her İHA aynı modeli kendi içinde çalıştırır ve aynı komutları
// aldığı için hepsi aynı hedefe gider (merkez yok).
class VirtualStructure {
public:
    VirtualStructure(FormationType type, int count, double spacing_m,
                     const StructureLimits& limits = StructureLimits());

    // Merkezi ve yönelimi hemen verilen yere koyar; hız sıfırlanır.
    void reset(const Vec3& center, const Attitude& attitude);

    // Yeni formasyona geçer; slotlar formation_change_s süresince eskisinden yenisine kayar.
    void setFormation(FormationType type, double spacing_m);

    void setTargetCenter(const Vec3& center);
    void setTargetAttitude(const Attitude& attitude);  // roll, pitch, yaw: derece

    // dt_s saniye ilerletir. Hız, ivme ve dönme hızı sınırlıdır.
    void step(double dt_s);

    const Vec3& center() const { return center_; }
    const Vec3& velocity() const { return velocity_; }
    const Attitude& attitude() const { return attitude_; }
    int count() const { return count_; }

    // Şu anki slot konumları (ortak NED).
    std::vector<Vec3> slotPositions() const;
    Vec3 slotPosition(int slot) const;

    // Merkez ve yönelim hedefe verilen toleranslar içinde mi, formasyon geçişi bitti mi?
    bool atTarget(double position_tol_m, double angle_tol_deg) const;

private:
    Vec3 currentOffset(int slot) const;

    int count_;
    StructureLimits limits_;
    std::vector<Vec3> from_offsets_;
    std::vector<Vec3> to_offsets_;
    double blend_{1.0};  // 0 = eski formasyon, 1 = yeni formasyon

    Vec3 center_;
    Vec3 velocity_;
    Attitude attitude_;
    Vec3 target_center_;
    Attitude target_attitude_;
};

}  // namespace kuzgun