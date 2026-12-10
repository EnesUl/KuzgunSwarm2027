// onboard/mission/dynamic_swarm.cpp
//
// NE YAPAR
//   Görev 1'i baştan sona uçakta yürütür.
//
// NASIL YAPAR
//   YKİ'den yalnızca başlatma alır. QR'ı okuyan İHA ham metni yayınlar, herkes aynısını
//   ayrıştırır. Sıra: formasyon, manevra, irtifa, birey çıkarma; her adımdan sonra w kadar
//   bekleme ve 'herkes yerinde' onayı. QR okunamazsa taban üstünde alçalma ve ileri geri
//   arama; yine olmazsa home'a dönüp baştan başlar.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/mission/dynamic_swarm.hpp
//   Kullandığı:
//     - onboard/formation/virtual_structure.hpp
//     - onboard/swarm/consensus.hpp
//     - onboard/swarm/world_model.hpp
//     - onboard/mission/detach_rejoin.hpp
//     - onboard/safety/limits.hpp
//     - common/config.hpp
