// common/link.hpp
//
// NE YAPAR
//   Mesaj gönderip alan bağlantı için soyut arayüz.
//
// NASIL YAPAR
//   Bayt gönderme ve alma geri çağrısı. Gerçek uçuşta UDP, simülasyonda bellek içi bağlantı
//   aynı arayüzü uygular; üst katman farkı bilmez.
//
// İLİŞKİLİ DOSYALAR
//   Onu kullanan:
//     - common/udp_link.hpp
//     - gcs/command_sender.hpp
//     - gcs/swarm_model.hpp
//     - onboard/core/drone_node.hpp
//     - onboard/swarm/swarm_comm.hpp
//     - sim/sim_link.hpp
