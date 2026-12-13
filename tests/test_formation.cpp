// tests/test_formation.cpp
//
// NE YAPAR
//   Formasyon matematiğini sınar.
//
// NASIL YAPAR
//   Merkez ve aralık, atamanın deterministikliği, pitch işareti.
//
// İLİŞKİLİ DOSYALAR
//   Kullandığı:
//     - onboard/formation/shapes.hpp
//     - onboard/formation/slot_assignment.hpp
//     - onboard/formation/virtual_structure.hpp
//     - common/geo.hpp

// Şimdilik kurulum istemeyen basit kontroller; GoogleTest'e sonra taşınacak.
// Derleme (kök klasörden):
//   g++ -std=c++17 -Wall -Wextra -I. common/geo.cpp onboard/formation/*.cpp tests/test_formation.cpp -o test_formation
//   ./test_formation
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <numeric>
#include <vector>

#include "common/geo.hpp"
#include "onboard/formation/shapes.hpp"
#include "onboard/formation/slot_assignment.hpp"
#include "onboard/formation/virtual_structure.hpp"

using namespace kuzgun;

static int failures = 0;

static void check(bool ok, const char* name) {
    if (!ok) {
        std::printf("KALDI %s\n", name);
        ++failures;
    }
}

static void expectNear(const char* name, double got, double want, double tol) {
    if (std::fabs(got - want) > tol) {
        std::printf("KALDI %s: %.6f, beklenen %.6f\n", name, got, want);
        ++failures;
    }
}

static double minPairDistance(const std::vector<Vec3>& p) {
    double best = 1e18;
    for (std::size_t i = 0; i < p.size(); ++i)
        for (std::size_t j = i + 1; j < p.size(); ++j) best = std::min(best, (p[i] - p[j]).norm());
    return best;
}

static void testShapes() {
    const FormationType types[] = {FormationType::Arrowhead, FormationType::V, FormationType::Line};
    for (FormationType t : types) {
        for (int n : {2, 3, 4, 5, 7, 10}) {
            const std::vector<Vec3> o = formationOffsets(t, n, 6.0);
            check(static_cast<int>(o.size()) == n, "şekil: sayı");
            Vec3 sum;
            for (const Vec3& v : o) sum = sum + v;
            expectNear("şekil: ağırlık merkezi", sum.norm(), 0.0, 1e-9);
            expectNear("şekil: en yakın mesafe", minPairDistance(o), 6.0, 1e-9);
            for (const Vec3& v : o) expectNear("şekil: düz", v.down, 0.0, 1e-12);
        }
    }
    check(formationOffsets(FormationType::Line, 0, 5.0).empty(), "şekil: sıfır İHA");
    check(formationOffsets(FormationType::Line, 3, 0.0).empty(), "şekil: sıfır aralık");

    // Ok başında uç (slot 0) en önde, V'de en arkada, çizgide hepsi aynı hizada.
    const auto arrow = formationOffsets(FormationType::Arrowhead, 5, 5.0);
    const auto vee = formationOffsets(FormationType::V, 5, 5.0);
    const auto line = formationOffsets(FormationType::Line, 5, 5.0);
    for (std::size_t i = 1; i < 5; ++i) {
        check(arrow[0].north > arrow[i].north, "ok başı: uç önde");
        check(vee[0].north < vee[i].north, "V: uç arkada");
        expectNear("çizgi: aynı hiza", line[i].north, line[0].north, 1e-12);
    }
    check(line[0].east < line[4].east, "çizgi: soldan sağa");
    // Üç İHA'lı ok başı simetrik: slot 1 sağda, slot 2 solda.
    const auto a3 = formationOffsets(FormationType::Arrowhead, 3, 5.0);
    expectNear("ok başı: simetri", a3[1].east, -a3[2].east, 1e-12);
    check(a3[1].east > 0.0, "ok başı: ilk sağ");
}

static double totalCost(const std::vector<Vec3>& d, const std::vector<Vec3>& s,
                        const std::vector<int>& a) {
    double c = 0.0;
    for (std::size_t i = 0; i < d.size(); ++i) {
        const Vec3 diff = d[i] - s[static_cast<std::size_t>(a[i])];
        c += diff.north * diff.north + diff.east * diff.east + diff.down * diff.down;
    }
    return c;
}

static void testAssignment() {
    std::uint32_t seed = 12345;
    auto rnd = [&seed]() {
        seed = seed * 1664525u + 1013904223u;
        return static_cast<double>((seed >> 8) & 0xFFFF) / 65535.0 * 40.0 - 20.0;
    };
    for (int n = 1; n <= 7; ++n) {
        for (int trial = 0; trial < 30; ++trial) {
            std::vector<Vec3> d, s;
            for (int i = 0; i < n; ++i) {
                d.push_back({rnd(), rnd(), rnd() * 0.1});
                s.push_back({rnd(), rnd(), rnd() * 0.1});
            }
            const std::vector<int> a = assignSlots(d, s);
            // geçerli bir permütasyon mu
            std::vector<int> sorted = a;
            std::sort(sorted.begin(), sorted.end());
            std::vector<int> ident(static_cast<std::size_t>(n));
            std::iota(ident.begin(), ident.end(), 0);
            check(sorted == ident, "atama: permütasyon");
            // en iyisiyle karşılaştır (kaba kuvvet)
            std::vector<int> perm = ident;
            double best = 1e18;
            do {
                best = std::min(best, totalCost(d, s, perm));
            } while (std::next_permutation(perm.begin(), perm.end()));
            expectNear("atama: en düşük maliyet", totalCost(d, s, a), best, 1e-6);
            check(assignSlots(d, s) == a, "atama: aynı girdi aynı sonuç");
        }
    }
    check(assignSlots({}, {}).empty(), "atama: boş");
    check(assignSlots({{0, 0, 0}}, {{0, 0, 0}, {1, 1, 1}}).empty(), "atama: sayı uyuşmaz");

    // Eşitlikte: hepsi aynı yerde, sonuç sabit ve geçerli olmalı.
    const std::vector<Vec3> same(4, Vec3{0, 0, 0});
    const std::vector<int> t1 = assignSlots(same, same);
    check(t1 == assignSlots(same, same), "atama: eşitlikte sabit");
    check(t1 == std::vector<int>({0, 1, 2, 3}), "atama: eşitlikte küçük ID küçük slot");

    // Kesişmeyen yollar: İHA'lar zaten slotlara yakınsa yerlerini korur.
    const std::vector<Vec3> d{{0, 0, 0}, {0, 10, 0}, {0, 20, 0}};
    const std::vector<Vec3> s{{1, 0, 0}, {1, 10, 0}, {1, 20, 0}};
    check(assignSlots(d, s) == std::vector<int>({0, 1, 2}), "atama: yakın slot");
}

static void testGeometry() {
    // Yalnızca yaw: çizgi formasyonu (doğu-batı) 90 derecede kuzey-güneye döner.
    VirtualStructure line(FormationType::Line, 3, 5.0);
    line.reset({0, 0, -10}, {0, 0, 90});
    const auto p = line.slotPositions();
    expectNear("yaw 90: slot0 kuzey", p[0].north, 5.0, 1e-9);   // doğu -5 -> kuzey +5
    expectNear("yaw 90: slot0 doğu", p[0].east, 0.0, 1e-9);
    expectNear("yaw 90: slot2 kuzey", p[2].north, -5.0, 1e-9);
    expectNear("yaw 90: yükseklik", p[1].down, -10.0, 1e-9);

    // Negatif pitch: öndekiler alçalır (down artar), arkadakiler yükselir.
    VirtualStructure arrow(FormationType::Arrowhead, 3, 5.0);
    arrow.reset({0, 0, -20}, {0, -10, 0});
    const auto q = arrow.slotPositions();
    check(q[0].down > -20.0, "pitch -10: uç alçalır");
    check(q[1].down < -20.0, "pitch -10: arka yükselir");
    // Aralık değişmez (sert gövde).
    expectNear("pitch: mesafe korunur", (q[0] - q[1]).norm(), 5.0, 1e-9);
    expectNear("pitch: mesafe korunur 2", (q[1] - q[2]).norm(), 5.0 * std::sqrt(2.0), 1e-9);

    // Pozitif roll: sağdakiler alçalır.
    VirtualStructure line2(FormationType::Line, 3, 5.0);
    line2.reset({0, 0, -20}, {10, 0, 0});
    const auto r = line2.slotPositions();
    check(r[2].down > -20.0, "roll +10: sağ alçalır");
    check(r[0].down < -20.0, "roll +10: sol yükselir");
    expectNear("roll: yatay genişlik", std::fabs(r[2].east - r[0].east),
               10.0 * std::cos(10.0 * 3.14159265358979323846 / 180.0), 1e-9);
}

static void testMotion() {
    StructureLimits lim;
    VirtualStructure vs(FormationType::Arrowhead, 3, 5.0, lim);
    vs.reset({0, 0, -10}, {0, 0, 0});
    vs.setTargetCenter({40, 30, -20});
    vs.setTargetAttitude({0, -10, 170});

    const double dt = 0.05;
    Vec3 prev_v;
    double max_speed = 0.0, max_accel = 0.0, max_up = 0.0;
    int steps = 0;
    while (!vs.atTarget(0.02, 0.5) && steps < 20000) {
        vs.step(dt);
        const Vec3 v = vs.velocity();
        max_speed = std::max(max_speed, std::hypot(v.north, v.east));
        max_up = std::max(max_up, std::fabs(v.down));
        max_accel = std::max(max_accel, (v - prev_v).norm() / dt);
        prev_v = v;
        ++steps;
    }
    check(steps < 20000, "hareket: hedefe vardı");
    check(max_speed <= lim.max_speed_mps + 1e-9, "hareket: yatay hız sınırı");
    check(max_up <= lim.max_climb_mps + 1e-9, "hareket: dikey hız sınırı");
    check(max_accel <= lim.max_accel_mps2 + 1e-6, "hareket: ivme sınırı");
    expectNear("hareket: son kuzey", vs.center().north, 40.0, 0.03);
    expectNear("hareket: son yaw", vs.attitude().yaw_deg, 170.0, 0.6);

    // Hedefi aşmamalı (salınım yok).
    VirtualStructure vs2(FormationType::Line, 3, 5.0, lim);
    vs2.reset({0, 0, -10}, {0, 0, 0});
    vs2.setTargetCenter({25, 0, -10});
    double farthest = 0.0;
    for (int i = 0; i < 4000; ++i) {
        vs2.step(dt);
        farthest = std::max(farthest, vs2.center().north);
    }
    check(farthest <= 25.0 + 1e-6, "hareket: hedefi aşmıyor");

    // Yaw kısa yoldan döner: -170 -> 170, negatif yönde 20 derece.
    VirtualStructure vs3(FormationType::Line, 3, 5.0, lim);
    vs3.reset({0, 0, -10}, {0, 0, -170});
    vs3.setTargetAttitude({0, 0, 170});
    vs3.step(0.5);  // 20 derece/sn * 0.5 sn = 10 derece, negatif yönde
    expectNear("yaw: kısa yoldan", wrapDeg(vs3.attitude().yaw_deg + 170.0), -10.0, 1e-6);
}

static void testFormationChange() {
    StructureLimits lim;
    lim.formation_change_s = 4.0;
    VirtualStructure vs(FormationType::Line, 3, 5.0, lim);
    vs.reset({0, 0, -10}, {0, 0, 0});
    const auto before = vs.slotPositions();

    vs.setFormation(FormationType::Arrowhead, 6.0);
    check(!vs.atTarget(0.1, 0.1), "geçiş: sürerken hedefte değil");
    const auto at0 = vs.slotPositions();
    for (std::size_t i = 0; i < 3; ++i) expectNear("geçiş: başlangıç aynı", (at0[i] - before[i]).norm(), 0.0, 1e-9);

    vs.step(2.0);  // yarı yol
    const auto mid = vs.slotPositions();
    const auto goal = formationOffsets(FormationType::Arrowhead, 3, 6.0);
    for (std::size_t i = 0; i < 3; ++i) {
        const Vec3 expect = Vec3{0, 0, -10} + (goal[i] + (before[i] - Vec3{0, 0, -10})) * 0.5;
        expectNear("geçiş: orta nokta", (mid[i] - expect).norm(), 0.0, 1e-9);
    }
    vs.step(2.0);
    const auto after = vs.slotPositions();
    for (std::size_t i = 0; i < 3; ++i)
        expectNear("geçiş: son", (after[i] - (Vec3{0, 0, -10} + goal[i])).norm(), 0.0, 1e-9);
    check(vs.atTarget(0.1, 0.1), "geçiş: bitti");
}

int main() {
    testShapes();
    testAssignment();
    testGeometry();
    testMotion();
    testFormationChange();
    std::printf(failures == 0 ? "GECTI\n" : "%d hata\n", failures);
    return failures == 0 ? 0 : 1;
}