// onboard/core/drone_node.hpp
//
// NE YAPAR
//   Bütün modülleri birleştiren sınıfın arayüzü.
//
// NASIL YAPAR
//   Vehicle ve iki Link (sürü ağı, görüntü süreci) dışarıdan verilir; aynı sınıf hem gerçek
//   uçakta hem simülasyonda çalışır. tick(zaman) tek döngü adımıdır.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/core/drone_node.cpp
//   Kullandığı:
//     - onboard/flight/vehicle.hpp
//     - common/link.hpp
//     - common/config.hpp
//   Onu kullanan:
//     - onboard/apps/flight_main.cpp
//     - sim/swarm_sim.cpp
//     - tests/test_mission_flow.cpp
