// onboard/safety/failsafe.cpp
//
// NE YAPAR
//   Arızaları izler ve karar verir.
//
// NASIL YAPAR
//   Komşu kaybında bekler, kalan sayıya göre devam eder (formasyon ve manevra puanı en az 3
//   İHA, navigasyon ve irtifa en az 2). Düşük batarya ve bozuk GPS'te bekler veya iner. YKİ
//   kaybı Görev 1'de bilerek yok sayılır. Kumanda ve offboard kaybı PX4 tarafında ele alınır.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/safety/failsafe.hpp
//   Kullandığı:
//     - common/config.hpp
//   Haberleştiği:
//     - px4/pixhawk248.params
