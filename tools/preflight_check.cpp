// tools/preflight_check.cpp
//
// NE YAPAR
//   Uçuştan önce yazılım ayarlarını denetler.
//
// NASIL YAPAR
//   PX4 parametrelerini parametre dosyasıyla karşılaştırır; takım ID, QR koordinatları, home,
//   geofence, kamera ve komşu bağlantısını kontrol eder. Her madde için GEÇTİ veya KALDI
//   yazar.
//
// İLİŞKİLİ DOSYALAR
//   Kullandığı:
//     - onboard/flight/mavsdk_vehicle.hpp
//     - common/config.hpp
//     - px4/pixhawk248.params
