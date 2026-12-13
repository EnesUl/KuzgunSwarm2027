// onboard/formation/shapes.hpp
//
// NE YAPAR
//   Formasyon slotlarını üreten fonksiyonların arayüzü.
//
// NASIL YAPAR
//   Girdi: formasyon türü, İHA sayısı, aralık. Çıktı: her slotun merkeze göre yeri.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/formation/shapes.cpp
//   Kullandığı:
//     - common/types.hpp
//   Onu kullanan:
//     - onboard/formation/virtual_structure.hpp
//     - tests/test_formation.cpp

#pragma once

#include <vector>

#include "common/types.hpp"

namespace kuzgun {

// Formasyon gövdesine göre slot yerleri: north = ileri, east = sağ, down = aşağı.
// Ağırlık merkezi sıfırdır. Slot sırası: ok başı ve V'de 0 = uç, sonra sırayla sağ, sol, sağ...;
// çizgide soldan sağa. count <= 0 veya spacing_m <= 0 ise boş liste döner.
// spacing_m: yan yana iki İHA arasındaki mesafe (şartnamedeki "ajanlar arası mesafe").
std::vector<Vec3> formationOffsets(FormationType type, int count, double spacing_m);

}  // namespace kuzgun