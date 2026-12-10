// tools/pi_benchmark.cpp
//
// NE YAPAR
//   Zero 2W'nin yeterli olup olmadığını ölçer.
//
// NASIL YAPAR
//   15 dakika boyunca setpoint döngüsü, renk tespiti ve QR çözmeyi birlikte koşturur; döngü
//   boşluğu, kare hızı, çözme süresi, boş bellek ve swap, sıcaklık, kartlar arası paket
//   kaybını eşiklerle karşılaştırır.
//
// İLİŞKİLİ DOSYALAR
//   Kullandığı:
//     - onboard/vision/camera.hpp
//     - onboard/vision/qr_detector.hpp
//     - onboard/vision/color_zone_detector.hpp
//     - common/udp_link.hpp
