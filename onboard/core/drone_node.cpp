// onboard/core/drone_node.cpp
//
// NE YAPAR
//   Her döngü adımında veri akışını yürütür.
//
// NASIL YAPAR
//   Sıra: telemetriyi oku, gelen mesajları dünya modeline işle, aktif görev sanal yapı
//   hedefini üretsin, bu İHA'nın slot hedefini hesapla, güvenlik filtresinden geçir, setpoint
//   gönder, durumu yayınla ve kaydet. Görüntü sürecine poz ve 'QR ara' isteği yollar, gelen QR
//   metnini ve renkli alanları sürüye duyurur. Ayrılan İHA'da slot hedefi yerine ayrılma
//   akışının hedefi kullanılır.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/core/drone_node.hpp
//   Kullandığı:
//     - onboard/swarm/swarm_comm.hpp
//     - onboard/swarm/world_model.hpp
//     - onboard/swarm/consensus.hpp
//     - onboard/formation/virtual_structure.hpp
//     - onboard/safety/collision_avoidance.hpp
//     - onboard/safety/limits.hpp
//     - onboard/safety/failsafe.hpp
//     - onboard/mission/dynamic_swarm.hpp
//     - onboard/mission/semi_auto.hpp
//     - common/geo.hpp
//     - common/logger.hpp
