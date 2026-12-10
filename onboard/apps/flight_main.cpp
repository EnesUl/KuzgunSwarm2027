// onboard/apps/flight_main.cpp
//
// NE YAPAR
//   kuzgun_flight programının giriş noktası.
//
// NASIL YAPAR
//   Ayarları yükler, MavsdkVehicle ile iki UDP bağlantısını (sürü ağı ve görüntü süreci)
//   kurar, DroneNode'u oluşturup sabit hızlı döngüyü (en az 10 Hz setpoint) çalıştırır. Hangi
//   İHA olduğu drone.jsonc veya komut satırından gelir.
//
// İLİŞKİLİ DOSYALAR
//   Kullandığı:
//     - onboard/core/drone_node.hpp
//     - onboard/flight/mavsdk_vehicle.hpp
//     - common/udp_link.hpp
//     - common/config.hpp
//     - common/logger.hpp
//   Onu kullanan:
//     - deploy/kuzgun-flight.service
//     - scripts/run_sitl.sh
//   Haberleştiği:
//     - onboard/apps/vision_main.cpp
