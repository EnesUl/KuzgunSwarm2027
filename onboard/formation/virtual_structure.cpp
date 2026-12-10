// onboard/formation/virtual_structure.cpp
//
// NE YAPAR
//   Her İHA'nın hedef konumunu hesaplar: p_i = c + Rz(psi) Ry(theta) Rx(phi) d_i.
//
// NASIL YAPAR
//   Hız ve ivme sınırlı yumuşak geçiş (osilasyon cezasına karşı). Yola çıkmadan formasyonu
//   hedefe döndürür; heading psi'ye eşitlenir. Eğim, yeni formasyon veya manevra gelene kadar
//   korunur. Negatif pitch'te öndekiler alçalır.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/formation/virtual_structure.hpp
//   Kullandığı:
//     - common/config.hpp
