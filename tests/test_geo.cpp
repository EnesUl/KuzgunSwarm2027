// tests/test_geo.cpp
//
// NE YAPAR
//   Koordinat dönüşümlerini sınar.
//
// NASIL YAPAR
//   Gidiş dönüş hatası, orijin ofseti, açı sarması.
//
// İLİŞKİLİ DOSYALAR
//   Kullandığı:
//     - common/geo.hpp

// Şimdilik kurulum istemeyen basit kontroller; GoogleTest'e sonra taşınacak.
#include <cmath>
#include <cstdio>

#include "common/geo.hpp"

using namespace kuzgun;

static int failures = 0;

static void expectNear(const char* name, double got, double want, double tol) {
    if (std::fabs(got - want) > tol) {
        std::printf("KALDI %s: %.6f, beklenen %.6f\n", name, got, want);
        ++failures;
    }
}

int main() {
    const GeoPoint origin{41.0, 29.0, 100.0};

    // 0.001 derece enlem yaklaşık 111.3 m kuzeydir.
    const Vec3 north = geoToNed(origin, {41.001, 29.0, 100.0});
    expectNear("kuzey", north.north, 111.32, 0.1);
    expectNear("kuzeyde doğu", north.east, 0.0, 1e-6);

    const Vec3 up = geoToNed(origin, {41.0, 29.0, 115.0});
    expectNear("yukarı", up.down, -15.0, 1e-9);

    const Vec3 start{50.0, -30.0, -20.0};
    const Vec3 back = geoToNed(origin, nedToGeo(origin, start));
    expectNear("gidiş dönüş", (back - start).norm(), 0.0, 1e-6);

    const Vec3 offset{3.0, 4.0, 0.0};
    expectNear("yerel çerçeve", (localToCommon(commonToLocal(start, offset), offset) - start).norm(),
               0.0, 1e-9);

    expectNear("wrap 190", wrapDeg(190.0), -170.0, 1e-9);
    expectNear("wrap -190", wrapDeg(-190.0), 170.0, 1e-9);
    expectNear("wrap 540", wrapDeg(540.0), -180.0, 1e-9);

    std::printf(failures == 0 ? "GECTI\n" : "%d hata\n", failures);
    return failures == 0 ? 0 : 1;
}