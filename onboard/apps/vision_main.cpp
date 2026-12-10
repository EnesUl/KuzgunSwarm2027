// onboard/apps/vision_main.cpp
//
// NE YAPAR
//   kuzgun_vision programının giriş noktası.
//
// NASIL YAPAR
//   Kameradan kare alır; renk tespitini sürekli, QR çözmeyi yalnızca uçuş süreci istediğinde
//   çalıştırır. Sonuçları yerel UDP ile uçuş sürecine yollar. Ayrı süreç olduğu için
//   yavaşlaması veya çökmesi setpoint akışını durdurmaz.
//
// İLİŞKİLİ DOSYALAR
//   Kullandığı:
//     - onboard/vision/camera.hpp
//     - onboard/vision/qr_detector.hpp
//     - onboard/vision/color_zone_detector.hpp
//     - onboard/vision/geolocation.hpp
//     - common/udp_link.hpp
//     - common/messages.hpp
//     - common/config.hpp
//   Onu kullanan:
//     - deploy/kuzgun-vision.service
//   Haberleştiği:
//     - onboard/apps/flight_main.cpp
