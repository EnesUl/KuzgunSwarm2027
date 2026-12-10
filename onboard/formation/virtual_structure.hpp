// onboard/formation/virtual_structure.hpp
//
// NE YAPAR
//   Formasyonu tek bir sanal gövde gibi hareket ettiren modelin arayüzü.
//
// NASIL YAPAR
//   Durum: merkez c, yön psi, pitch theta, roll phi. Komutlar: git, dön, eğil, irtifa
//   değiştir, hız ver.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/formation/virtual_structure.cpp
//   Kullandığı:
//     - common/types.hpp
//     - onboard/formation/shapes.hpp
//     - onboard/formation/slot_assignment.hpp
//   Onu kullanan:
//     - onboard/core/drone_node.cpp
//     - onboard/mission/detach_rejoin.cpp
//     - onboard/mission/dynamic_swarm.cpp
//     - onboard/mission/semi_auto.cpp
//     - tests/test_formation.cpp
