// onboard/swarm/swarm_comm.cpp
//
// NE YAPAR
//   Sürü mesajlarını gönderir ve alır.
//
// NASIL YAPAR
//   Durumu 5-10 Hz yayınlar. Olayları (QR içeriği, onay, renkli alan) sıra numarasıyla birkaç
//   kez tekrarlar ve yinelenenleri eler. YKİ komutları ve joystick mesajları da buradan girer.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/swarm/swarm_comm.hpp
//   Kullandığı:
//     - common/config.hpp
//   Haberleştiği:
//     - gcs/command_sender.cpp
//     - gcs/swarm_model.cpp
