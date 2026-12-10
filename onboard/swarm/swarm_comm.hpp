// onboard/swarm/swarm_comm.hpp
//
// NE YAPAR
//   Durum ve olay yayınlama, gelen mesajları teslim etme arayüzü.
//
// NASIL YAPAR
//   Link üzerinde çalışır; periyodik durum mesajı ile kaybolmaması gereken olay mesajı
//   ayrıdır.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/swarm/swarm_comm.cpp
//   Kullandığı:
//     - common/link.hpp
//     - common/messages.hpp
//   Onu kullanan:
//     - onboard/core/drone_node.cpp
