// sim/kinematic_vehicle.hpp
//
// NE YAPAR
//   Vehicle arayüzünün simülasyon gerçeklemesinin arayüzü.
//
// NASIL YAPAR
//   Gerçek uçakla aynı komutlar; ek olarak gürültü ve rüzgâr ayarları.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: sim/kinematic_vehicle.cpp
//   Kullandığı:
//     - onboard/flight/vehicle.hpp
//   Onu kullanan:
//     - sim/swarm_sim.cpp
//     - tests/test_mission_flow.cpp
//     - tests/test_sim.cpp

#pragma once

#include <random>

#include "common/types.hpp"
#include "onboard/flight/vehicle.hpp"

namespace kuzgun {

struct KinematicParams {
    double max_speed_mps{5.0};          // yatay hız sınırı
    double max_climb_mps{2.0};          // yükselme hızı sınırı
    double max_descent_mps{1.5};        // alçalma hızı sınırı
    double max_accel_mps2{3.0};         // ivme sınırı (3B)
    double max_yaw_rate_dps{90.0};
    double position_gain{1.0};          // konum modunda istenen hız = kazanç * hata (1/s)
    double wind_compensation_s{2.0};    // kontrolcünün rüzgârı kestirme süresi (PX4'teki integral)
    double land_speed_mps{0.7};         // iniş modunda alçalma hızı
    double arm_delay_s{0.5};            // arm'dan sonra motorların hazır olması
    double land_disarm_delay_s{1.0};    // yere değdikten sonra kendiliğinden disarm
    double offboard_timeout_s{0.5};     // bu süre setpoint gelmezse PX4 gibi offboard'dan çıkar
    double battery_drain_percent_per_s{0.08};  // havadayken
    double position_noise_m{0.0};       // telemetri konumuna eklenen gürültünün std sapması
    double velocity_noise_mps{0.0};     // telemetri hızına eklenen gürültünün std sapması
};

// Hız ve ivme sınırlı nokta modeli. PX4'ün davranışını yeter kadar taklit eder ki aynı üst
// katman kodu hem bununla hem gerçek uçakla çalışsın:
//   - startOffboard'dan önce en az bir taze setpoint ister; setpoint akışı offboard_timeout_s
//     kesilirse offboard'dan çıkıp olduğu yerde bekler.
//   - Havadayken disarm'ı reddeder; land() yere indirip land_disarm_delay_s sonra disarm eder.
//   - Arm'dan sonra arm_delay_s boyunca kalkmaz.
//   - Rüzgâr İHA'yı iter; kontrolcü onu wind_compensation_s içinde kestirip telafi eder.
// Konumlar ortak NED'dedir; PX4 yerel çerçeve ofseti yoktur. Yer, başlangıç konumunun down
// değeridir. Roll ve pitch telemetride 0'dır.
//
// Zaman yalnızca step() ile ilerler (gerçek zamandan bağımsız, simülasyon hızlı koşar).
// Rastgelelik verilen tohumla belirlenir; aynı tohum aynı koşuyu verir.
class KinematicVehicle : public Vehicle {
public:
    KinematicVehicle(const Vec3& start_position, double start_yaw_deg = 0.0,
                     const KinematicParams& params = KinematicParams(), unsigned seed = 1);

    bool connect() override;
    bool arm() override;
    bool disarm() override;
    bool startOffboard() override;
    bool stopOffboard() override;
    bool land() override;
    bool setPosition(const Vec3& target, double yaw_deg) override;
    bool setVelocity(const Vec3& velocity, double yaw_deg) override;
    Telemetry telemetry() const override;  // gürültülü, son step()'teki ölçüm

    // dt_s saniye ilerletir.
    void step(double dt_s);

    // Sabit rüzgâr, ortak NED, m/s.
    void setWind(const Vec3& wind_mps) { wind_ = wind_mps; }

    // Bağlantıyı koparır: bütün komutlar false döner, telemetri donar, İHA son modunda devam
    // eder (offboard ise setpoint gelmediği için beklemeye geçer).
    void setConnectionLost(bool lost) { connection_lost_ = lost; }

    // Gürültüsüz gerçek durum; ölçüt ve test içindir, uçuş kodu kullanmaz.
    const Vec3& truePosition() const { return position_; }
    const Vec3& trueVelocity() const { return velocity_; }
    double trueYawDeg() const { return yaw_deg_; }
    bool inOffboard() const { return mode_ == Mode::Offboard; }
    bool landing() const { return mode_ == Mode::Land; }
    double time() const { return time_s_; }

private:
    enum class Mode { Hold, Offboard, Land };
    enum class SetpointKind { None, Position, Velocity };

    bool usable() const { return connected_ && !connection_lost_; }
    double heightAboveGround() const { return ground_down_ - position_.down; }
    void enterHold();
    Vec3 positionControl(const Vec3& target) const;
    void updateTelemetry();

    KinematicParams params_;
    std::mt19937 rng_;

    bool connected_{false};
    bool connection_lost_{false};
    bool armed_{false};
    bool in_air_{false};
    double armed_at_s_{0.0};
    double touched_down_at_s_{-1.0};  // iniş modunda yere değdiği an; -1 = değmedi
    Mode mode_{Mode::Hold};

    SetpointKind setpoint_kind_{SetpointKind::None};
    Vec3 setpoint_;                  // konum ya da hız, türüne göre
    double setpoint_yaw_deg_{0.0};
    double setpoint_time_s_{-1.0};   // son setpoint'in geldiği an

    Vec3 hold_position_;
    double hold_yaw_deg_{0.0};

    double ground_down_;
    double time_s_{0.0};
    Vec3 position_;
    Vec3 velocity_;       // yere göre hız
    Vec3 air_velocity_;   // havaya göre hız; yere göre hız = bu + rüzgâr
    Vec3 wind_;
    Vec3 wind_estimate_;  // kontrolcünün rüzgâr kestirimi
    double yaw_deg_;
    double battery_percent_{100.0};

    Telemetry telemetry_;
};

}  // namespace kuzgun
