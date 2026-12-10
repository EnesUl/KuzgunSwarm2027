# KuzgunSwarm2027

TEKNOFEST Sürü İHA yarışması için sürü yazılımı. C++17, MAVSDK 4.x, PX4 (Pixhawk 2.4.8),
Raspberry Pi Zero 2W, OpenCV, Qt 6. ROS 2 kullanılmaz.

> **Durum:** iskelet aşaması. Dosyaların içinde henüz kod yok; her dosya ne yapacağını, nasıl
> yapacağını ve hangi dosyalarla ilişkili olduğunu anlatır. Proje şu an derlenmez.

## Veri akışı

```
YKİ (kuzgun_gcs)  --- başlat / joystick --->  bütün İHA'lar
                  <-- telemetri, QR ------

Her İHA (Pi Zero 2W):
  kuzgun_vision  --- QR metni, renkli alan --->  kuzgun_flight  --- MAVLink --->  Pixhawk 2.4.8
                 <-- poz, "QR ara" -----------

kuzgun_flight  <--- durum ve olay mesajları (UDP yayın) --->  diğer İHA'lar
```

Üç kural tasarımın temelidir:

1. Her İHA aynı programı çalıştırır; YKİ karar vermez ve kesilse de görev sürer.
2. Görev mantığı donanımı yalnızca `Vehicle` ve `Link` arayüzleriyle görür; aynı kod
   simülasyonda ve uçakta çalışır.
3. Görüntü işleme ayrı süreçtir; yavaşlaması setpoint akışını durdurmaz.

## Dizin yapısı ve dosyalar

### Kök

- `CMakeLists.txt`: Projenin üst derleme dosyası

### `cmake/` Derleme ayarları

- `Dependencies.cmake`: Dış kütüphaneleri bulur
- `aarch64-toolchain.cmake`: Pi için çapraz derleme ayarı

### `docker/` Çapraz derleme ortamı

- `Dockerfile.cross`: arm64 derleme ortamı

### `config/` Ayar dosyaları

- `drone.example.jsonc`: İHA'ya özel ayar örneği
- `formation.jsonc`: Hareket ve tolerans ayarları
- `mission.jsonc`: Takım ID, QR koordinatları, home
- `network.jsonc`: Adres, port ve yayın hızları
- `safety.jsonc`: Güvenlik sınırları
- `vision.jsonc`: Kamera ve algılama ayarları

### `px4/` Uçuş kontrolcü

- `pixhawk248.params`: Pixhawk parametreleri

### `common/` Uçak, YKİ ve simülasyonun ortak kodu

- `CMakeLists.txt`: Ortak kütüphaneyi derler
- `config.hpp / .cpp`: Ayar dosyalarını okur
- `geo.hpp / .cpp`: GPS ve ortak çerçeve dönüşümleri
- `link.hpp`: Soyut bağlantı arayüzü
- `logger.hpp / .cpp`: Uçuş kaydı
- `messages.hpp / .cpp`: Ağ mesajları
- `qr_mission.hpp / .cpp`: QR içeriği ayrıştırıcı
- `types.hpp`: Ortak temel tipler
- `udp_link.hpp / .cpp`: UDP bağlantısı

### `onboard/` Uçak yazılımı

- `CMakeLists.txt`: Uçak yazılımını derler

### `onboard/apps/` Çalışan programlar

- `flight_main.cpp`: Uçuş süreci giriş noktası
- `vision_main.cpp`: Görüntü süreci giriş noktası

### `onboard/core/` Birleştirici katman

- `drone_node.hpp / .cpp`: Bir İHA'nın beyni

### `onboard/flight/` Pixhawk arayüzü

- `mavsdk_vehicle.hpp / .cpp`: Pixhawk bağlantısı (MAVSDK)
- `vehicle.hpp`: Soyut uçuş kontrolcü arayüzü

### `onboard/swarm/` Sürü haberleşmesi ve ortak durum

- `consensus.hpp / .cpp`: Dağıtık eşzamanlama
- `swarm_comm.hpp / .cpp`: İHA'lar arası haberleşme
- `world_model.hpp / .cpp`: Sürünün paylaşılan durumu

### `onboard/formation/` Formasyon ve hareket

- `shapes.hpp / .cpp`: Formasyon şekilleri
- `slot_assignment.hpp / .cpp`: Slot ataması
- `virtual_structure.hpp / .cpp`: Sanal yapı hareket modeli

### `onboard/safety/` Güvenlik

- `collision_avoidance.hpp / .cpp`: Çarpışma önleme
- `failsafe.hpp / .cpp`: Arıza kararları
- `limits.hpp / .cpp`: İrtifa, geofence ve hız sınırları

### `onboard/mission/` Görevler

- `detach_rejoin.hpp / .cpp`: Birey çıkarma ve ekleme
- `dynamic_swarm.hpp / .cpp`: Görev 1 durum makinesi
- `semi_auto.hpp / .cpp`: Görev 2 yarı otonom kontrol

### `onboard/vision/` Algılama

- `camera.hpp / .cpp`: Kamera okuma
- `color_zone_detector.hpp / .cpp`: Kırmızı ve mavi alan tespiti
- `geolocation.hpp / .cpp`: Pikselden yer konumuna
- `qr_detector.hpp / .cpp`: QR bulma ve çözme

### `gcs/` Yer kontrol istasyonu

- `CMakeLists.txt`: YKİ'yi derler
- `command_sender.hpp / .cpp`: Komut gönderme
- `joystick.hpp / .cpp`: Joystick okuma
- `log_replay.hpp / .cpp`: Kayıt oynatma
- `main.cpp`: YKİ giriş noktası
- `main_window.hpp / .cpp`: Ana pencere
- `map_view.hpp / .cpp`: Üstten harita görünümü
- `qr_panel.hpp / .cpp`: QR içeriği paneli
- `swarm_model.hpp / .cpp`: Telemetri modeli

### `sim/` Simülasyon

- `CMakeLists.txt`: Simülasyonu derler
- `kinematic_vehicle.hpp / .cpp`: Kinematik İHA modeli
- `sim_link.hpp / .cpp`: Bellek içi ağ
- `swarm_sim.cpp`: Tek süreçte sürü simülasyonu

### `sim/gazebo/` Gazebo sahası

- `competition_field.sdf`: Gazebo yarışma sahası

### `tools/` Yardımcı programlar

- `CMakeLists.txt`: Yardımcı programları derler
- `generate_field.cpp`: Rastgele test sahası üretir
- `pi_benchmark.cpp`: Pi Zero 2W karar testi
- `preflight_check.cpp`: Uçuş öncesi kontrol

### `tests/` Testler

- `CMakeLists.txt`: Testleri derler
- `test_formation.cpp`: Formasyon testleri
- `test_geo.cpp`: Dönüşüm testleri
- `test_messages.cpp`: Mesaj testleri
- `test_mission_flow.cpp`: Uçtan uca görev testi
- `test_qr_mission.cpp`: QR ayrıştırıcı testleri
- `test_safety.cpp`: Güvenlik testleri

### `scripts/` Geliştirme betikleri

- `build.sh`: Bilgisayarda derle ve test et
- `cross_build.sh`: Pi için derle
- `deploy.sh`: Pi'lere yükle
- `run_sitl.sh`: 3 İHA'lık SITL başlat

### `deploy/` Pi kurulumu ve servisler

- `kuzgun-flight.service`: Uçuş süreci servisi
- `kuzgun-vision.service`: Görüntü süreci servisi
- `pi_setup.sh`: Yeni Pi kurulumu

## İş paketi ve klasör eşlemesi

| Paket | Klasör veya dosya |
| --- | --- |
| WP1 Altyapı ve simülasyon | `cmake/`, `docker/`, `sim/`, `scripts/`, `tools/generate_field.cpp` |
| WP2 Uçuş arayüzü | `onboard/flight/`, `px4/`, `common/geo.*` |
| WP3 Haberleşme ve ortak durum | `common/messages.*`, `common/udp_link.*`, `onboard/swarm/` |
| WP4 Formasyon ve hareket | `onboard/formation/` |
| WP5 Güvenlik | `onboard/safety/` |
| WP6 Görev yöneticisi | `onboard/core/`, `onboard/mission/dynamic_swarm.*`, `common/qr_mission.*` |
| WP7 Algılama | `onboard/vision/` |
| WP8 Birey çıkarma ve ekleme | `onboard/mission/detach_rejoin.*` |
| WP9 Yarı otonom | `onboard/mission/semi_auto.*`, `gcs/joystick.*` |
| WP10 Yer kontrol istasyonu | `gcs/` |

## Yazmaya başlama sırası

1. `common/types.hpp`, `common/config.*`, `common/geo.*`
2. `onboard/flight/` ve `scripts/run_sitl.sh`: simülasyonda 3 İHA kaldırıp indirme
3. `common/messages.*`, `common/udp_link.*`, `onboard/swarm/`
4. `onboard/formation/`, `onboard/safety/`
5. `onboard/mission/semi_auto.*` ve `gcs/` (Görev 2)
6. `onboard/vision/`, `onboard/mission/` (Görev 1)

CI (GitHub Actions) henüz eklenmedi; kod yazılmaya başlayınca eklenecek.
