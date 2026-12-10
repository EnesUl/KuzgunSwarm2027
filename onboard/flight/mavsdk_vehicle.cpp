// onboard/flight/mavsdk_vehicle.cpp
//
// NE YAPAR
//   Pixhawk ile MAVLink üzerinden konuşur.
//
// NASIL YAPAR
//   MAVSDK 4.x (.hpp başlıkları): Action, Offboard, Telemetry ve Param eklentileri. Gerçek
//   uçakta TELEM2 ile Pi UART, SITL'de UDP. Ortak NED hedefini PX4 yerel NED'ine çevirip
//   Offboard'a verir. MAVSDK geri çağrılarında yalnızca veri kopyalanır, bekleme yapılmaz.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/flight/mavsdk_vehicle.hpp
//   Kullandığı:
//     - common/geo.hpp
//     - common/logger.hpp
//   Haberleştiği:
//     - px4/pixhawk248.params
