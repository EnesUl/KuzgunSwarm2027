// common/geo.hpp
//
// NE YAPAR
//   GPS koordinatı ile sürünün ortak yerel çerçevesi arasındaki dönüşümlerin arayüzü.
//
// NASIL YAPAR
//   Durumsuz fonksiyonlar: GPS'ten ortak NED'e ve geri, ortak NED'den bir İHA'nın PX4 yerel
//   NED'ine, açı normalizasyonu.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: common/geo.cpp
//   Kullandığı:
//     - common/types.hpp
//   Onu kullanan:
//     - gcs/map_view.cpp
//     - onboard/core/drone_node.cpp
//     - onboard/flight/mavsdk_vehicle.cpp
//     - onboard/mission/detach_rejoin.cpp
//     - tests/test_geo.cpp
