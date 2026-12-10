// common/config.hpp
//
// NE YAPAR
//   config/ altındaki ayarların tipli karşılıkları ve yükleme fonksiyonları.
//
// NASIL YAPAR
//   Her ayar dosyası için bir struct: görev, formasyon, güvenlik, ağ, görüntü ve İHA ayarı.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: common/config.cpp
//   Kullandığı:
//     - common/types.hpp
//   Onu kullanan:
//     - common/udp_link.cpp
//     - gcs/main.cpp
//     - onboard/apps/flight_main.cpp
//     - onboard/apps/vision_main.cpp
//     - onboard/core/drone_node.hpp
//     - onboard/formation/virtual_structure.cpp
//     - onboard/mission/dynamic_swarm.cpp
//     - onboard/mission/semi_auto.cpp
//     - onboard/safety/collision_avoidance.cpp
//     - onboard/safety/failsafe.cpp
//     - onboard/safety/limits.hpp
//     - onboard/swarm/swarm_comm.cpp
//     - onboard/swarm/world_model.cpp
//     - onboard/vision/camera.cpp
//     - onboard/vision/color_zone_detector.cpp
//     - onboard/vision/geolocation.cpp
//     - onboard/vision/qr_detector.cpp
//     - sim/swarm_sim.cpp
//     - tools/preflight_check.cpp
