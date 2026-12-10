// common/qr_mission.cpp
//
// NE YAPAR
//   QR'ın JSON metnini görev adımlarına çevirir.
//
// NASIL YAPAR
//   nlohmann/json. Şartname Şekil 2 biçimi: qr, w, mis (görev setleri: frm, mnv, alt), team
//   (takım ID: [görev seti, sonraki QR]). Yalnızca kendi takımımızın setini seçer; sonraki QR
//   0 ise son noktadır. Birey çıkarma komutunun biçimi örnekte yok: yeni komut kolay eklenecek
//   yapıda yazılır, bilinmeyen komut kayda geçer.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: common/qr_mission.hpp
