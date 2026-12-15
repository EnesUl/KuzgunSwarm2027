// tests/test_sim.cpp
//
// NE YAPAR
//   Sahte İHA'yı ve bellek içi ağı sınar.
//
// NASIL YAPAR
//   Kalkış ve iniş, hız sınırları, arm gecikmesi, offboard zaman aşımı, rüzgâr, bağlantı kaybı;
//   ağda yayın, %20 kayıp, kapalı uç, gecikme ve sıra değişmesi.
//
// İLİŞKİLİ DOSYALAR
//   Kullandığı:
//     - sim/kinematic_vehicle.hpp
//     - sim/sim_link.hpp
//     - common/messages.hpp

// Şimdilik kurulum istemeyen basit kontroller; GoogleTest'e sonra taşınacak.
// Derleme (kök klasörden):
//   g++ -std=c++17 -Wall -Wextra -I. common/geo.cpp sim/kinematic_vehicle.cpp sim/sim_link.cpp \
//       tests/test_sim.cpp -o test_sim
//   ./test_sim
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <memory>
#include <vector>

#include "common/messages.hpp"
#include "sim/kinematic_vehicle.hpp"
#include "sim/sim_link.hpp"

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

static constexpr double kDt = 0.05;  // 20 Hz, uçuş döngüsü gibi

// Hedefe offboard konum setpoint'i yollayarak seconds saniye uçar.
static void flyTo(KinematicVehicle& v, const Vec3& target, double yaw_deg, double seconds) {
    for (double t = 0.0; t < seconds; t += kDt) {
        v.setPosition(target, yaw_deg);
        v.step(kDt);
    }
}

// Bağlan, arm et, kalk ve hedefe yerleş.
static void takeOff(KinematicVehicle& v, const Vec3& target) {
    v.connect();
    v.arm();
    v.setPosition(target, 0.0);
    v.startOffboard();
    flyTo(v, target, 0.0, 30.0);
}

// ---------------------------------------------------------------------------------------------
// KinematicVehicle
// ---------------------------------------------------------------------------------------------

static void testTakeoffAndLand() {
    KinematicVehicle sim(Vec3{0, 0, 0});
    Vehicle& v = sim;  // üst katman yalnızca Vehicle'ı görür

    check(!v.arm(), "kalkış: bağlanmadan arm olmaz");
    check(v.connect(), "kalkış: bağlan");
    check(!v.startOffboard(), "kalkış: setpoint olmadan offboard başlamaz");
    check(v.arm(), "kalkış: arm");
    check(v.telemetry().armed, "kalkış: telemetri armed");

    const Vec3 target{10, 5, -10};
    check(v.setPosition(target, 90.0), "kalkış: setpoint");
    check(v.startOffboard(), "kalkış: offboard");

    const KinematicParams p;
    double max_horizontal = 0.0, max_climb = 0.0;
    for (double t = 0.0; t < 40.0; t += kDt) {
        v.setPosition(target, 90.0);
        sim.step(kDt);
        const Vec3& vel = sim.trueVelocity();
        max_horizontal = std::max(max_horizontal, std::hypot(vel.north, vel.east));
        max_climb = std::max(max_climb, -vel.down);
    }
    check(max_horizontal <= p.max_speed_mps + 1e-9, "kalkış: yatay hız sınırı");
    check(max_climb <= p.max_climb_mps + 1e-9, "kalkış: yükselme hızı sınırı");
    expectNear("kalkış: hedefte", (v.telemetry().pose.position - target).norm(), 0.0, 0.05);
    expectNear("kalkış: yön", v.telemetry().pose.attitude.yaw_deg, 90.0, 0.5);
    check(v.telemetry().in_air, "kalkış: havada");
    check(v.telemetry().battery_percent < 100.0, "kalkış: batarya azalıyor");
    check(!v.disarm(), "kalkış: havada disarm reddedilir");

    check(v.land(), "iniş: land");
    for (double t = 0.0; t < 30.0; t += kDt) sim.step(kDt);
    expectNear("iniş: yerde", sim.truePosition().down, 0.0, 1e-9);
    expectNear("iniş: yatayda yerinde", std::hypot(sim.truePosition().north - target.north,
                                                    sim.truePosition().east - target.east),
               0.0, 0.1);
    check(!v.telemetry().in_air, "iniş: havada değil");
    check(!v.telemetry().armed, "iniş: kendiliğinden disarm");
}

static void testArmDelay() {
    KinematicVehicle v(Vec3{0, 0, 0});
    v.connect();
    v.arm();
    v.setPosition(Vec3{0, 0, -10}, 0.0);
    v.startOffboard();
    flyTo(v, Vec3{0, 0, -10}, 0.0, 0.4);
    expectNear("arm gecikmesi: henüz kalkmadı", v.truePosition().down, 0.0, 1e-9);
    flyTo(v, Vec3{0, 0, -10}, 0.0, 0.6);
    check(v.truePosition().down < -0.01, "arm gecikmesi: sonra kalkıyor");
}

static void testOffboardTimeout() {
    KinematicVehicle v(Vec3{0, 0, 0});
    takeOff(v, Vec3{0, 0, -10});
    check(v.inOffboard(), "zaman aşımı: başta offboard");

    flyTo(v, Vec3{100, 0, -10}, 0.0, 3.0);  // hızlanırken setpoint kesilsin
    Vec3 hold_at;
    double waited = 0.0;
    while (v.inOffboard() && waited < 2.0) {
        v.step(kDt);
        waited += kDt;
    }
    hold_at = v.truePosition();
    check(!v.inOffboard(), "zaman aşımı: offboard'dan çıktı");
    expectNear("zaman aşımı: süresi", waited, KinematicParams().offboard_timeout_s, kDt + 1e-9);
    check(!v.startOffboard(), "zaman aşımı: bayat setpoint ile yeniden başlamaz");

    for (double t = 0.0; t < 15.0; t += kDt) v.step(kDt);
    expectNear("zaman aşımı: olduğu yerde bekliyor", (v.truePosition() - hold_at).norm(), 0.0, 0.5);
    check(v.telemetry().in_air, "zaman aşımı: havada");
}

static void testWind() {
    KinematicVehicle v(Vec3{0, 0, 0});
    const Vec3 target{0, 0, -10};
    takeOff(v, target);

    v.setWind(Vec3{2.0, -1.0, 0.0});
    double max_error = 0.0;
    for (double t = 0.0; t < 30.0; t += kDt) {
        v.setPosition(target, 0.0);
        v.step(kDt);
        max_error = std::max(max_error, (v.truePosition() - target).norm());
    }
    check(max_error > 0.3, "rüzgâr: İHA'yı itiyor");
    expectNear("rüzgâr: kontrolcü telafi ediyor", (v.truePosition() - target).norm(), 0.0, 0.05);
}

static void testConnectionLost() {
    KinematicVehicle v(Vec3{0, 0, 0});
    takeOff(v, Vec3{0, 0, -10});
    flyTo(v, Vec3{50, 0, -10}, 0.0, 2.0);

    const Vec3 last_seen = v.telemetry().pose.position;
    v.setConnectionLost(true);
    check(!v.setPosition(Vec3{0, 0, -10}, 0.0), "bağlantı kaybı: komut gitmez");
    check(!v.land(), "bağlantı kaybı: land gitmez");
    for (double t = 0.0; t < 5.0; t += kDt) v.step(kDt);
    expectNear("bağlantı kaybı: telemetri donar", (v.telemetry().pose.position - last_seen).norm(),
               0.0, 1e-12);
    check((v.truePosition() - last_seen).norm() > 0.5, "bağlantı kaybı: İHA hareket etmeye devam");
    check(!v.inOffboard(), "bağlantı kaybı: setpoint kesilince bekler");

    v.setConnectionLost(false);
    check(v.land(), "bağlantı geri geldi: land");
}

static void testNoise() {
    KinematicParams p;
    p.position_noise_m = 0.5;
    KinematicVehicle a(Vec3{0, 0, 0}, 0.0, p, 7);
    KinematicVehicle b(Vec3{0, 0, 0}, 0.0, p, 7);
    KinematicVehicle c(Vec3{0, 0, 0}, 0.0, p, 8);
    double sum = 0.0, sum_sq = 0.0;
    bool same = true, differs = false;
    const int n = 4000;
    for (int i = 0; i < n; ++i) {
        a.step(kDt);
        b.step(kDt);
        c.step(kDt);
        const double na = a.telemetry().pose.position.north;
        same = same && na == b.telemetry().pose.position.north;
        differs = differs || na != c.telemetry().pose.position.north;
        sum += na;
        sum_sq += na * na;
    }
    check(same, "gürültü: aynı tohum aynı koşu");
    check(differs, "gürültü: farklı tohum farklı koşu");
    expectNear("gürültü: ortalama", sum / n, 0.0, 0.05);
    expectNear("gürültü: std sapma", std::sqrt(sum_sq / n), 0.5, 0.05);
    expectNear("gürültü: gerçek konum etkilenmez", a.truePosition().north, 0.0, 1e-12);
}

// ---------------------------------------------------------------------------------------------
// SimLink ve SimNetwork
// ---------------------------------------------------------------------------------------------

// Gelen paketleri biriktiren uç.
struct Endpoint {
    std::unique_ptr<SimLink> link;
    std::vector<Bytes> got;

    explicit Endpoint(SimNetwork& net) : link(net.createLink()) {
        link->setReceiveHandler([this](const Bytes& p) { got.push_back(p); });
    }
};

static void testBroadcast() {
    SimNetwork net;
    Endpoint a(net), b(net), c(net);
    const Bytes packet{1, 2, 3};

    check(a.link->send(packet), "yayın: gönder");
    check(b.link->poll() == 1 && c.link->poll() == 1, "yayın: herkese bir kopya");
    check(b.got.size() == 1 && b.got[0] == packet, "yayın: içerik aynı");
    check(a.link->poll() == 1, "yayın: gönderen kendi paketini de alır");

    SimNetworkParams no_echo;
    no_echo.echo_to_sender = false;
    net.setParams(no_echo);
    a.link->send(packet);
    check(a.link->poll() == 0, "yayın: echo kapalıyken kendine gelmez");
    check(b.link->poll() == 1, "yayın: echo kapalıyken diğerine gelir");
}

static void testLoss() {
    SimNetworkParams p;
    p.loss_rate = 0.2;
    p.echo_to_sender = false;
    SimNetwork net(p, 42);
    Endpoint a(net), b(net);

    const int n = 10000;
    for (int i = 0; i < n; ++i) a.link->send(Bytes{static_cast<std::uint8_t>(i)});
    b.link->poll();
    const double received = static_cast<double>(b.got.size()) / n;
    expectNear("kayıp: %20", 1.0 - received, 0.2, 0.02);
    check(net.stats().lost + b.got.size() == static_cast<std::uint64_t>(n),
          "kayıp: sayılar tutarlı");
}

static void testDisabled() {
    SimNetwork net;
    Endpoint a(net), b(net);

    a.link->send(Bytes{1});
    b.link->setEnabled(false);  // bekleyen paket de kaybolur
    check(b.link->poll() == 0, "kapalı uç: bekleyen paket gitti");
    a.link->send(Bytes{2});
    check(b.link->poll() == 0, "kapalı uç: yeni paket gelmez");
    check(!b.link->send(Bytes{3}), "kapalı uç: gönderemez");

    b.link->setEnabled(true);
    a.link->send(Bytes{4});
    check(b.link->poll() == 1 && b.got.back() == Bytes{4}, "kapalı uç: açılınca yine alır");
}

static void testLatencyAndReorder() {
    SimNetworkParams p;
    p.min_latency_s = 0.1;
    p.max_latency_s = 0.1;
    p.echo_to_sender = false;
    SimNetwork net(p);
    Endpoint a(net), b(net);

    net.setTime(0.0);
    a.link->send(Bytes{1});
    net.setTime(0.05);
    check(b.link->poll() == 0, "gecikme: erken gelmez");
    net.setTime(0.1);
    check(b.link->poll() == 1, "gecikme: zamanında gelir");

    p.min_latency_s = 0.0;
    p.max_latency_s = 0.2;
    net.setParams(p);
    b.got.clear();
    for (int i = 0; i < 100; ++i) a.link->send(Bytes{static_cast<std::uint8_t>(i)});
    net.setTime(10.0);
    b.link->poll();
    bool reordered = false;
    for (std::size_t i = 1; i < b.got.size(); ++i) reordered = reordered || b.got[i][0] < b.got[i - 1][0];
    check(b.got.size() == 100, "gecikme: hepsi gelir");
    check(reordered, "gecikme: değişken gecikmede sıra değişebilir");
}

static void testLimitsAndLifetime() {
    auto net = std::make_unique<SimNetwork>();
    Endpoint a(*net), b(*net);

    check(!a.link->send(Bytes(kMaxPacketSize + 1, 0)), "boyut: büyük paket reddedilir");
    check(a.link->send(Bytes(kMaxPacketSize, 0)), "boyut: sınırdaki paket gider");

    // Handler'da cevap gönderen uç aynı poll()'da kendi cevabını almaz.
    int replies = 0;
    b.link->setReceiveHandler([&](const Bytes&) {
        ++replies;
        b.link->send(Bytes{9});
    });
    check(b.link->poll() == 1 && replies == 1, "döngü: tek teslim");
    check(b.link->poll() == 1 && replies == 2, "döngü: cevap sonraki poll'da");

    net.reset();  // ağ uçlardan önce giderse uçlar sessizce kapanır
    check(!a.link->send(Bytes{1}), "ömür: ağsız uç gönderemez");
    check(a.link->poll() == 0, "ömür: ağsız uç boş");
}

int main() {
    testTakeoffAndLand();
    testArmDelay();
    testOffboardTimeout();
    testWind();
    testConnectionLost();
    testNoise();
    testBroadcast();
    testLoss();
    testDisabled();
    testLatencyAndReorder();
    testLimitsAndLifetime();
    std::printf(failures == 0 ? "GECTI\n" : "%d hata\n", failures);
    return failures == 0 ? 0 : 1;
}
