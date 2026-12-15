// onboard/formation/slot_assignment.hpp
//
// NE YAPAR
//   Hangi İHA'nın hangi slota geçeceğini veren arayüz.
//
// NASIL YAPAR
//   Girdi: İHA konumları ve slot konumları. Çıktı: İHA ID'sinden slota eşleme.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/formation/slot_assignment.cpp
//   Kullandığı:
//     - common/types.hpp
//   Onu kullanan:
//     - onboard/core/drone_node.cpp
//     - tests/test_formation.cpp

#pragma once

#include <vector>

#include "common/types.hpp"

namespace kuzgun {

// Hangi İHA hangi slota gidecek. Konumlar aynı çerçevede olmalı (ortak NED).
// drones: İHA'lar, ID'si küçükten büyüğe sıralı. slots: slotların dünya konumu.
// Dönüş: result[i] = i. İHA'nın gideceği slotun indeksi. Sayılar eşit değilse veya liste boşsa
// boş döner.
std::vector<int> assignSlots(const std::vector<Vec3>& drones, const std::vector<Vec3>& slots);

}  // namespace kuzgun