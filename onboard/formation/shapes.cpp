// onboard/formation/shapes.cpp
//
// NE YAPAR
//   Ok başı, V ve çizgi formasyonlarını üretir.
//
// NASIL YAPAR
//   Ofsetlerin ağırlık merkezi sıfıra getirilir; herhangi bir N için çalışır. Ok başında uç
//   önde, V'de uç arkada (Şekil 3'ten okumamız; jüriye sorulacak).
//   Şekil 3-> Şartnameden
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/formation/shapes.hpp

#include "onboard/formation/shapes.hpp"

#include <cmath>

namespace kuzgun {
namespace {

// Şekil 3'ten okuma: ok başında uç önde, V'de uç arkada. Jüriden teyit edilene kadar
// değiştirmek için tek yer burası.
constexpr bool kArrowheadTipForward = true;

// Kollar ileri-geri eksenle 45 derece açı yapar: uçtan ilk İHA'ya ve aynı koldaki komşulara
// mesafe tam spacing_m olur.
constexpr double kArmAngleRad = 3.14159265358979323846 / 4.0;

void centerOnOrigin(std::vector<Vec3>& offsets) {
    Vec3 sum;
    for (const Vec3& o : offsets) sum = sum + o;
    const Vec3 mean = sum * (1.0 / static_cast<double>(offsets.size()));
    for (Vec3& o : offsets) o = o - mean;
}

std::vector<Vec3> chevron(int count, double spacing_m, bool tip_forward) {
    std::vector<Vec3> offsets(static_cast<std::size_t>(count));
    const double back = std::cos(kArmAngleRad) * spacing_m;
    const double side = std::sin(kArmAngleRad) * spacing_m;
    for (int i = 1; i < count; ++i) {
        const int rank = (i + 1) / 2;
        const double right = (i % 2 == 1) ? 1.0 : -1.0;
        const double along = tip_forward ? -rank * back : rank * back;
        offsets[static_cast<std::size_t>(i)] = {along, right * rank * side, 0.0};
    }
    return offsets;
}

}  // namespace

std::vector<Vec3> formationOffsets(FormationType type, int count, double spacing_m) {
    if (count <= 0 || spacing_m <= 0.0) return {};

    std::vector<Vec3> offsets;
    switch (type) {
        case FormationType::Arrowhead:
            offsets = chevron(count, spacing_m, kArrowheadTipForward);
            break;
        case FormationType::V:
            offsets = chevron(count, spacing_m, !kArrowheadTipForward);
            break;
        case FormationType::Line:
            offsets.resize(static_cast<std::size_t>(count));
            for (int i = 0; i < count; ++i) {
                offsets[static_cast<std::size_t>(i)] = {0.0, i * spacing_m, 0.0};
            }
            break;
    }
    centerOnOrigin(offsets);
    return offsets;
}

}  // namespace kuzgun