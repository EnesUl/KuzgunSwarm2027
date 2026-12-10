// onboard/mission/semi_auto.cpp
//
// NE YAPAR
//   Kumanda komutlarını sürü hareketine çevirir.
//
// NASIL YAPAR
//   Hareket modu: pitch ileri geri, roll sağ sol, yaw formasyon rotasyonu, throttle irtifa.
//   Manevra modu: merkez sabit, pitch ve roll eğim, yaw dönme, throttle irtifa. Kalkış, iniş
//   ve formasyon değişimi tuşlardan. Her İHA aynı girdiyi kendisi işler; girdi kesilirse sürü
//   yerinde bekler.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/mission/semi_auto.hpp
//   Kullandığı:
//     - onboard/formation/virtual_structure.hpp
//     - onboard/swarm/consensus.hpp
//     - common/config.hpp
