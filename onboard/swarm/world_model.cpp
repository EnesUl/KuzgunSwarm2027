// onboard/swarm/world_model.cpp
//
// NE YAPAR
//   Tabloyu gelen mesajlarla günceller.
//
// NASIL YAPAR
//   Verinin yaşını gönderenin saatinden değil paketin alındığı andan ölçer (Pi saatleri eşit
//   olmayabilir). Süresi dolan İHA kayıp sayılır. Aynı rengin birden çok tespitini ortalamayla
//   birleştirir.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/swarm/world_model.hpp
//   Kullandığı:
//     - common/config.hpp
