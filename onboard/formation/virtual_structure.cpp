// onboard/formation/virtual_structure.cpp
//
// NE YAPAR
//   Her İHA'nın hedef konumunu hesaplar: p_i = c + Rz(psi) Ry(theta) Rx(phi) d_i.
//
// NASIL YAPAR
//   Hız, ivme ve dönme hızı sınırlı yumuşak geçiş (osilasyon cezasına karşı); formasyon
//   değişiminde slotlar eskisinden yenisine kayar. Yola çıkmadan formasyonu hedefe döndürür;
//   heading psi'ye eşitlenir. Eğim, yeni formasyon veya manevra gelene kadar korunur. Negatif
//   pitch'te öndekiler alçalır.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/formation/virtual_structure.hpp
//   Kullandığı:
//     - common/geo.hpp
//     - onboard/formation/shapes.hpp

#include "onboard/formation/virtual_structure.hpp"

#include <algorithm>
#include <cmath>

#include "common/geo.hpp"
#include "onboard/formation/shapes.hpp"

namespace kuzgun {
namespace {

constexpr double kPi = 3.14159265358979323846;
constexpr double kDegToRad = kPi / 180.0;

// p = Rz(yaw) Ry(pitch) Rx(roll) d, NED ve havacılık işaretleriyle:
// yaw artı = saat yönü (kuzey -> doğu), pitch artı = burun yukarı, roll artı = sağ kanat aşağı.
Vec3 rotate(const Vec3& d, const Attitude& a) {
    const double cr = std::cos(a.roll_deg * kDegToRad), sr = std::sin(a.roll_deg * kDegToRad);
    const double cp = std::cos(a.pitch_deg * kDegToRad), sp = std::sin(a.pitch_deg * kDegToRad);
    const double cy = std::cos(a.yaw_deg * kDegToRad), sy = std::sin(a.yaw_deg * kDegToRad);

    // Rx
    const double x1 = d.north;
    const double y1 = cr * d.east - sr * d.down;
    const double z1 = sr * d.east + cr * d.down;
    // Ry
    const double x2 = cp * x1 + sp * z1;
    const double y2 = y1;
    const double z2 = -sp * x1 + cp * z1;
    // Rz
    return {cy * x2 - sy * y2, sy * x2 + cy * y2, z2};
}

double moveAngle(double current_deg, double target_deg, double max_step_deg) {
    const double diff = wrapDeg(target_deg - current_deg);
    const double step = std::max(-max_step_deg, std::min(max_step_deg, diff));
    return current_deg + step;
}

// Hedefe giderken hız: sınıra kadar, ama durabilecek kadar yavaş ve tek adımda hedefi
// geçmeyecek kadar küçük.
// Durma mesafesi hesabında bu adımda gidilecek yol (current_speed * dt) düşülür; yoksa ayrık
// adımlar yüzünden hedef biraz aşılır.
double desiredSpeed(double distance, double current_speed, double max_speed, double accel,
                    double dt) {
    if (distance <= 0.0) return 0.0;
    const double brake_distance = std::max(0.0, distance - current_speed * dt);
    return std::min({max_speed, std::sqrt(2.0 * accel * brake_distance), distance / dt});
}

}  // namespace

VirtualStructure::VirtualStructure(FormationType type, int count, double spacing_m,
                                   const StructureLimits& limits)
    : count_(count), limits_(limits) {
    to_offsets_ = formationOffsets(type, count, spacing_m);
    from_offsets_ = to_offsets_;
}

void VirtualStructure::reset(const Vec3& center, const Attitude& attitude) {
    center_ = target_center_ = center;
    velocity_ = Vec3();
    attitude_ = target_attitude_ = attitude;
}

void VirtualStructure::setFormation(FormationType type, double spacing_m) {
    std::vector<Vec3> next = formationOffsets(type, count_, spacing_m);
    if (next.empty()) return;
    for (int i = 0; i < count_; ++i) from_offsets_[static_cast<std::size_t>(i)] = currentOffset(i);
    to_offsets_ = std::move(next);
    blend_ = 0.0;
}

void VirtualStructure::setTargetCenter(const Vec3& center) { target_center_ = center; }

void VirtualStructure::setTargetAttitude(const Attitude& attitude) {
    target_attitude_ = attitude;
}

void VirtualStructure::step(double dt_s) {
    if (dt_s <= 0.0) return;

    // Merkez: yatay ve dikey ayrı sınırlanır.
    const Vec3 err = target_center_ - center_;
    const double horizontal = std::hypot(err.north, err.east);
    const double vertical = std::fabs(err.down);
    const double hs = desiredSpeed(horizontal, std::hypot(velocity_.north, velocity_.east),
                                   limits_.max_speed_mps, limits_.max_accel_mps2, dt_s);
    const double vs = desiredSpeed(vertical, std::fabs(velocity_.down), limits_.max_climb_mps,
                                   limits_.max_accel_mps2, dt_s);
    Vec3 wanted;
    if (horizontal > 0.0) wanted = {err.north / horizontal * hs, err.east / horizontal * hs, 0.0};
    if (vertical > 0.0) wanted.down = (err.down > 0.0 ? 1.0 : -1.0) * vs;

    Vec3 dv = wanted - velocity_;
    const double max_dv = limits_.max_accel_mps2 * dt_s;
    const double dv_norm = dv.norm();
    if (dv_norm > max_dv) dv = dv * (max_dv / dv_norm);
    velocity_ = velocity_ + dv;
    center_ = center_ + velocity_ * dt_s;

    if (err.norm() < 0.005 && velocity_.norm() < 0.05) {
        center_ = target_center_;
        velocity_ = Vec3();
    }

    // Yönelim
    const double yaw_step = limits_.max_yaw_rate_dps * dt_s;
    const double tilt_step = limits_.max_tilt_rate_dps * dt_s;
    attitude_.yaw_deg = wrapDeg(moveAngle(attitude_.yaw_deg, target_attitude_.yaw_deg, yaw_step));
    attitude_.pitch_deg = moveAngle(attitude_.pitch_deg, target_attitude_.pitch_deg, tilt_step);
    attitude_.roll_deg = moveAngle(attitude_.roll_deg, target_attitude_.roll_deg, tilt_step);

    // Formasyon geçişi
    if (blend_ < 1.0) {
        blend_ = limits_.formation_change_s > 0.0
                     ? std::min(1.0, blend_ + dt_s / limits_.formation_change_s)
                     : 1.0;
    }
}

Vec3 VirtualStructure::currentOffset(int slot) const {
    const std::size_t i = static_cast<std::size_t>(slot);
    return from_offsets_[i] + (to_offsets_[i] - from_offsets_[i]) * blend_;
}

Vec3 VirtualStructure::slotPosition(int slot) const {
    if (slot < 0 || slot >= count_) return center_;
    return center_ + rotate(currentOffset(slot), attitude_);
}

std::vector<Vec3> VirtualStructure::slotPositions() const {
    std::vector<Vec3> out;
    out.reserve(static_cast<std::size_t>(count_));
    for (int i = 0; i < count_; ++i) out.push_back(slotPosition(i));
    return out;
}

bool VirtualStructure::atTarget(double position_tol_m, double angle_tol_deg) const {
    return (target_center_ - center_).norm() <= position_tol_m && blend_ >= 1.0 &&
           std::fabs(wrapDeg(target_attitude_.yaw_deg - attitude_.yaw_deg)) <= angle_tol_deg &&
           std::fabs(target_attitude_.pitch_deg - attitude_.pitch_deg) <= angle_tol_deg &&
           std::fabs(target_attitude_.roll_deg - attitude_.roll_deg) <= angle_tol_deg;
}

}  // namespace kuzgun