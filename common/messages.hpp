// common/messages.hpp
//
// NE YAPAR
//   İHA'lar, YKİ ve görüntü süreci arasında taşınan bütün mesajların tanımı.
//
// NASIL YAPAR
//   Ortak başlık (protokol sürümü, takım ID, tür, gönderen, sıra no) ve türler: DroneState,
//   ReadyAck, QrContent (ham metin), ZoneDetection, StructureState, Command, ManualControl,
//   VisionRequest (poz ve 'QR ara').
//
// İLİŞKİLİ DOSYALAR
//   Eşi: common/messages.cpp
//   Kullandığı:
//     - common/link.hpp
//     - common/types.hpp
//   Onu kullanan:
//     - gcs/command_sender.hpp
//     - gcs/joystick.hpp
//     - gcs/swarm_model.hpp
//     - onboard/apps/vision_main.cpp
//     - onboard/mission/semi_auto.hpp
//     - onboard/swarm/consensus.hpp
//     - onboard/swarm/swarm_comm.hpp
//     - onboard/swarm/world_model.hpp
//     - onboard/vision/geolocation.hpp
//     - tests/test_messages.cpp

#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <variant>

#include "common/link.hpp"
#include "common/types.hpp"

namespace kuzgun {

using TeamId = std::uint32_t;

// Paket düzeni ya da bir mesajın alanları değişince artırılır; farklı sürümlü paket atılır.
// types.hpp'deki enum'lar sayı olarak taşındığı için onların sırası değişince de artırılır.
constexpr std::uint8_t kProtocolVersion = 1;

constexpr DroneId kGcsId = 0;        // YKİ'nin gönderen kimliği; İHA kimlikleri 1'den başlar
constexpr DroneId kAllDrones = 255;  // Command::target için: bütün İHA'lar

// Bir paketin en büyük boyu. Wi-Fi MTU'su (1500) ile IP ve UDP başlıklarının altında kalır;
// paket bölünmez.
constexpr std::size_t kMaxPacketSize = 1200;

// Paketteki tür numarası. Numaralar protokolün parçasıdır; değiştirilmez, yeni tür sona eklenir.
enum class MessageType : std::uint8_t {
    DroneState = 1,
    ReadyAck = 2,
    StructureState = 3,
    Command = 4,
    ManualControl = 5,
    // Görüntü mesajları; yapılarını Gürkan ekler, Yunus inceler. Numaraları şimdiden ayrıldı.
    QrContent = 20,
    ZoneDetection = 21,
    VisionRequest = 22,
};

// ---------------------------------------------------------------------------------------------
// Sürü mesajları
// ---------------------------------------------------------------------------------------------

// Her İHA'nın periyodik durumu (network.jsonc: state_rate_hz). Konumlar ortak NED'dedir.
struct DroneState {
    Vec3 position;               // m
    Vec3 velocity;               // m/s
    double yaw_deg{0.0};         // 0 = kuzey, saat yönü
    MissionPhase phase{MissionPhase::Idle};
    std::uint16_t step{0};       // görev adım sayacı; bariyer ve uzlaşma aynı adımı eşler
    std::int8_t slot{-1};        // formasyondaki slot; -1 = formasyon dışında (yerde, ayrılmış)
    bool armed{false};
    bool in_air{false};
    double battery_percent{0.0};  // 0-100
};

// "Bu adımın hedefine vardım" onayı; consensus.hpp'deki bariyer bunları toplar.
struct ReadyAck {
    std::uint16_t step{0};
};

// Bir İHA'nın sanal yapı hakkındaki kendi kestirimi. Herkes aynı komutları işlediği için
// kestirimler aynı olmalıdır; paket kaybından doğan farkı consensus.hpp kapatır.
struct StructureState {
    std::uint16_t step{0};
    FormationType formation{FormationType::Arrowhead};
    double spacing_m{0.0};
    Vec3 center;     // ortak NED, m
    Vec3 velocity;   // m/s
    Attitude attitude;
};

// ---------------------------------------------------------------------------------------------
// YKİ mesajları
// ---------------------------------------------------------------------------------------------

enum class CommandType : std::uint8_t {
    Start = 1,         // görevi başlat; hangisi olduğu Command::mission'da
    Takeoff = 2,       // Command::altitude_m'ye kalk
    SetFormation = 3,  // Command::formation ve Command::spacing_m
    Hold = 4,          // olduğun yerde havada bekle
    Resume = 5,        // Hold'dan sonra göreve devam et
    ReturnHome = 6,
    Land = 7,
};

enum class MissionKind : std::uint8_t {
    DynamicSwarm = 1,  // Görev 1: QR'larla dinamik sürü
    SemiAuto = 2,      // Görev 2: joystick ile yarı otonom
};

// YKİ'den gelen komut. Kaybolmaması için olay olarak gönderilir: aynı komutun tekrarları aynı
// seq'i taşır, alıcı tekrarı eler. Yalnızca komut türünün kullandığı alanlar anlamlıdır.
struct Command {
    CommandType type{CommandType::Hold};
    DroneId target{kAllDrones};
    MissionKind mission{MissionKind::DynamicSwarm};     // Start
    FormationType formation{FormationType::Arrowhead};  // SetFormation
    double spacing_m{0.0};                              // SetFormation
    double altitude_m{0.0};                             // Takeoff: yerden yükseklik, yukarı +
};

enum class ManualMode : std::uint8_t {
    Move = 1,      // sürü hareket modu: eksenler merkezi ve yönü sürer
    Maneuver = 2,  // manevra modu: eksenler sanal yapıyı eğer (pitch, roll)
};

// Görev 2'de joystick'in o anki durumu; YKİ bunu sabit hızla yayınlar, kaybolan paketin yerine
// bir sonraki gelir. Eksenler [-1, 1] ve formasyon gövdesine göredir; 0 = dur.
struct ManualControl {
    ManualMode mode{ManualMode::Move};
    double forward{0.0};  // + ileri
    double right{0.0};    // + sağ
    double down{0.0};     // + alçal (NED kuralı)
    double yaw{0.0};      // + saat yönünde dön
    std::uint16_t buttons{0};  // tuş bit maskesi; bit anlamları semi_auto ve joystick arasında
};

// ---------------------------------------------------------------------------------------------
// Görüntü mesajları
// ---------------------------------------------------------------------------------------------
//
// QrContent (ham QR metni), ZoneDetection (renk, ortak NED merkez, yarıçap) ve VisionRequest
// (poz ve 'QR ara' isteği) buraya Gürkan tarafından eklenir ve Payload'a katılır. Tür
// numaraları MessageType'ta ayrıldı.

// ---------------------------------------------------------------------------------------------
// Mesaj ve paketleme
// ---------------------------------------------------------------------------------------------

using Payload = std::variant<DroneState, ReadyAck, StructureState, Command, ManualControl>;

struct Message {
    TeamId team_id{0};
    DroneId sender{0};
    // Gönderene göre artan sıra numarası. Her yeni mesaj yeni numara alır; bir olayın
    // tekrarları aynı numarayı taşır. Alıcı (gönderen, seq) ikilisiyle tekrarları eler.
    std::uint32_t seq{0};
    Payload payload;
};

MessageType typeOf(const Payload& payload);

enum class DecodeError : std::uint8_t {
    None,
    TooShort,      // başlığa veya CRC'ye yetmeyen paket
    TooLong,       // kMaxPacketSize'tan büyük
    BadCrc,
    WrongVersion,  // farklı kProtocolVersion
    WrongTeam,     // başka takımın paketi
    UnknownType,
    BadLength,     // gövde boyu türüne uymuyor
    BadValue,      // enum alanı tanımsız değerde
};

// Paket: [sürüm][takım ID][tür][gönderen][seq][gövde][CRC]; çok baytlı sayılar küçük endian.
// Gövdedeki ondalıklar float olarak taşınır (konumda 1 mm'den küçük kayıp). Gövde düzeni ve
// CRC messages.cpp'dedir.
Bytes encode(const Message& msg);

// Paketi çözer. Bozuk, yabancı takımın, farklı sürümün ya da bilinmeyen türün paketi için
// nullopt döner; error verilirse nedeni oraya yazılır.
std::optional<Message> decode(const Bytes& packet, TeamId expected_team,
                              DecodeError* error = nullptr);

}  // namespace kuzgun
