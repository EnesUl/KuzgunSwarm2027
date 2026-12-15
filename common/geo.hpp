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

#pragma once

#include "common/types.hpp"

namespace kuzgun {

// GPS noktasını origin'e göre ortak NED'e çevirir.
Vec3 geoToNed(const GeoPoint& origin, const GeoPoint& point);

// geoToNed'in tersi.
GeoPoint nedToGeo(const GeoPoint& origin, const Vec3& ned);

// local_origin: İHA'nın PX4 yerel sıfır noktasının ortak NED'deki yeri.
Vec3 commonToLocal(const Vec3& common, const Vec3& local_origin);
Vec3 localToCommon(const Vec3& local, const Vec3& local_origin);

// Açıyı [-180, 180) aralığına getirir.
double wrapDeg(double deg);

}  // namespace kuzgun