// onboard/safety/collision_avoidance.cpp
//
// NE YAPAR
//   İHA'ların birbirine yaklaşmasını engeller.
//
// NASIL YAPAR
//   Komşu konum ve hızlarından en yakın yaklaşmayı kestirir; asgari mesafenin altına
//   inilecekse itme vektörü ekler. Kilitlenmeyi ID önceliğiyle çözer. Hangi görev çalışırsa
//   çalışsın son söz bundadır.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/safety/collision_avoidance.hpp
//   Kullandığı:
//     - common/config.hpp
