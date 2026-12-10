// common/config.cpp
//
// NE YAPAR
//   Ayar dosyalarını okuyup doğrular.
//
// NASIL YAPAR
//   nlohmann/json ile, yorum satırlarını yok sayarak okur. Eksik veya mantıksız değerde (ör.
//   10 m altı irtifa tabanı, boş QR listesi) program açık bir hatayla başlamaz.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: common/config.hpp
//   Kullandığı:
//     - config/mission.jsonc
//     - config/formation.jsonc
//     - config/safety.jsonc
//     - config/network.jsonc
//     - config/vision.jsonc
//     - config/drone.example.jsonc
