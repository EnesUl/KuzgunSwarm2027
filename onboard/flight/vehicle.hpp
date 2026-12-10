// onboard/flight/vehicle.hpp
//
// NE YAPAR
//   Uçuş kontrolcüsü için soyut arayüz.
//
// NASIL YAPAR
//   Bağlanma, arm/disarm, offboard başlatma ve durdurma, konum ve hız setpoint'i, iniş,
//   telemetri (konum, tutum, iniş durumu, batarya). Üst katman MAVSDK'yı görmez; kinematik
//   simülasyon da bunu uygular.
//
// İLİŞKİLİ DOSYALAR
//   Kullandığı:
//     - common/types.hpp
//   Onu kullanan:
//     - onboard/core/drone_node.hpp
//     - onboard/flight/mavsdk_vehicle.hpp
//     - onboard/mission/detach_rejoin.hpp
//     - sim/kinematic_vehicle.hpp
