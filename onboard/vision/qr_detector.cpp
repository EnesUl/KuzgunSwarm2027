// onboard/vision/qr_detector.cpp
//
// NE YAPAR
//   QR kodunu bulur ve metnini çözer.
//
// NASIL YAPAR
//   OpenCV QR çözücüleri (QRCodeDetectorAruco, yedek QRCodeDetector). İşlemciyi korumak için
//   bilinen QR konumunun görüntüye düştüğü bölgeyi kırpar. Ön ölçüme göre QR kenarı yaklaşık
//   150 pikselden küçükse alçalma gerekir.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/vision/qr_detector.hpp
//   Kullandığı:
//     - onboard/vision/geolocation.hpp
//     - common/config.hpp
