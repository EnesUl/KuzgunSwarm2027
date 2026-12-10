// common/messages.hpp
//
// NE YAPAR
//   İHA'lar, YKİ ve görüntü süreci arasında taşınan bütün mesajların tanımı.
//
// NASIL YAPAR
//   Ortak başlık (protokol sürümü, takım ID, tür, gönderen, sıra no) ve türler: DroneState,
//   ReadyAck, QrContent (ham metin), ZoneDetection, StructureState, Command, ManualControl,
//   VisionRequest (poz ve 'QR ara').
//
// İLİŞKİLİ DOSYALAR
//   Eşi: common/messages.cpp
//   Kullandığı:
//     - common/types.hpp
//   Onu kullanan:
//     - gcs/command_sender.hpp
//     - gcs/joystick.hpp
//     - gcs/swarm_model.hpp
//     - onboard/apps/vision_main.cpp
//     - onboard/mission/semi_auto.hpp
//     - onboard/swarm/swarm_comm.hpp
//     - onboard/swarm/world_model.hpp
//     - onboard/vision/geolocation.hpp
//     - tests/test_messages.cpp
