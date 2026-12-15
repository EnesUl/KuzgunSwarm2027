// common/geo.cpp
//
// NE YAPAR
//   Dönüşümleri gerçekler.
//
// NASIL YAPAR
//   Saha küçük olduğu için origin çevresinde düz dünya yaklaşımı kullanır. Her PX4'ün yerel
//   sıfır noktası farklı olduğundan, PX4'ün bildirdiği GPS orijini ile ortak origin farkını
//   ofset olarak alır.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: common/geo.hpp

#include "common/geo.hpp"

#include <cmath>

namespace kuzgun {
namespace {

constexpr double kEarthRadiusM = 6378137.0;
constexpr double kDegToRad = 3.14159265358979323846 / 180.0;

}  // namespace

Vec3 geoToNed(const GeoPoint& origin, const GeoPoint& point) {
    const double north = (point.lat_deg - origin.lat_deg) * kDegToRad * kEarthRadiusM;
    const double east = (point.lon_deg - origin.lon_deg) * kDegToRad * kEarthRadiusM *
                        std::cos(origin.lat_deg * kDegToRad);
    return {north, east, origin.alt_m - point.alt_m};
}

GeoPoint nedToGeo(const GeoPoint& origin, const Vec3& ned) {
    const double lat = origin.lat_deg + ned.north / kEarthRadiusM / kDegToRad;
    const double lon = origin.lon_deg + ned.east /
                       (kEarthRadiusM * std::cos(origin.lat_deg * kDegToRad)) / kDegToRad;
    return {lat, lon, origin.alt_m - ned.down};
}

Vec3 commonToLocal(const Vec3& common, const Vec3& local_origin) { return common - local_origin; }

Vec3 localToCommon(const Vec3& local, const Vec3& local_origin) { return local + local_origin; }

double wrapDeg(double deg) {
    double wrapped = std::fmod(deg + 180.0, 360.0);
    if (wrapped < 0.0) wrapped += 360.0;
    return wrapped - 180.0;
}

}  // namespace kuzgun