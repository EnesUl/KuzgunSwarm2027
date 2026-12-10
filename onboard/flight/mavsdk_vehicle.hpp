// onboard/flight/mavsdk_vehicle.hpp
//
// NE YAPAR
//   Vehicle arayüzünün PX4 gerçeklemesinin arayüzü.
//
// NASIL YAPAR
//   MAVSDK nesnelerinin ömrü bu sınıftadır. Mavsdk üyesi, System ve eklentilerden önce
//   tanımlanır ki en son yok edilsin (v4 aksi durumda programı sonlandırır).
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/flight/mavsdk_vehicle.cpp
//   Kullandığı:
//     - onboard/flight/vehicle.hpp
//   Onu kullanan:
//     - onboard/apps/flight_main.cpp
//     - tools/preflight_check.cpp
