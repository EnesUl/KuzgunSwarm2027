// common/types.hpp
//
// NE YAPAR
//   Projenin ortak tipleri: İHA kimliği, 3B vektör, GPS noktası, poz, formasyon türü, görev
//   aşaması, renk.
//
// NASIL YAPAR
//   Yalnızca başlık dosyası; düz struct ve enum class. Birimler sabittir: metre, saniye,
//   derece; yerel eksenler NED (kuzey, doğu, aşağı). Başka proje dosyasına bağımlı değildir.
//
// İLİŞKİLİ DOSYALAR
//   Onu kullanan:
//     - common/config.hpp
//     - common/geo.hpp
//     - common/logger.hpp
//     - common/messages.hpp
//     - common/qr_mission.hpp
//     - onboard/flight/vehicle.hpp
//     - onboard/formation/shapes.hpp
//     - onboard/formation/slot_assignment.hpp
//     - onboard/formation/virtual_structure.hpp
//     - onboard/safety/limits.hpp
//     - onboard/swarm/world_model.hpp
//     - onboard/vision/geolocation.hpp
