// onboard/formation/slot_assignment.cpp
//
// NE YAPAR
//   Atamayı hesaplar.
//
// NASIL YAPAR
//   Mesafe kareleri toplamı en küçük atama (Hungarian algoritması); yollar daha az kesişir.
//   Eşitlikte küçük ID önce gelir, aynı girdi her uçakta aynı sonucu verir. İHA ayrılınca
//   yeniden atama yapılmaz.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/formation/slot_assignment.hpp
