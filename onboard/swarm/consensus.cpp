// onboard/swarm/consensus.cpp
//
// NE YAPAR
//   İHA'ların aynı adımda ve aynı merkezde kalmasını sağlar.
//
// NASIL YAPAR
//   Bariyer: canlı bütün İHA'lardan onay veya zaman aşımı gelince sonraki adıma geçilir.
//   Uzlaşma: her İHA kendi merkez ve açı değerini paylaşılanların ortalamasına yumuşakça çeker
//   (açılarda dairesel ortalama). Paket kaybından doğan fark birikmez; lider veya YKİ
//   gerekmez.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/swarm/consensus.hpp
