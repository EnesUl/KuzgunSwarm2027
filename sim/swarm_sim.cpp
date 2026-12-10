// sim/swarm_sim.cpp
//
// NE YAPAR
//   N İHA'yı tek süreçte koşturur.
//
// NASIL YAPAR
//   Her İHA için bir DroneNode, sabit adımlı sanal zaman (gerçek zamandan hızlı). Görüntü
//   süreci yerine, İHA QR noktasına gelince sahte QR ve renkli alan mesajı üretir. Rastgele 20
//   görev koşusu ve ölçüt raporu buradan alınır.
//
// İLİŞKİLİ DOSYALAR
//   Kullandığı:
//     - onboard/core/drone_node.hpp
//     - sim/kinematic_vehicle.hpp
//     - sim/sim_link.hpp
//     - common/config.hpp
//     - common/logger.hpp
