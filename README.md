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

## İş paketi (WP) ve klasör eşlemesi

WP, "work package" yani iş paketi demektir: planın yazılımı böldüğü on parça. Aşağıdaki tablo
her parçanın kodunun nerede durduğunu gösterir; ekip içinde iş bölmek içindir, kodda karşılığı yoktur.

| Paket | Ne işi | Klasör veya dosya |
| --- | --- | --- |
| WP1 Altyapı ve simülasyon | Derleme ve bilgisayarda uçurma | `cmake/`, `sim/`, `scripts/`, `tools/generate_field.cpp` |
| WP2 Uçuş arayüzü | Pixhawk'a komut verme | `onboard/flight/`, `px4/`, `common/geo.*` |
| WP3 Haberleşme ve ortak durum | İHA'ların birbiriyle konuşması | `common/messages.*`, `common/udp_link.*`, `onboard/swarm/` |
| WP4 Formasyon ve hareket | Ok başı, V, çizgi ve dönüşler | `onboard/formation/` |
| WP5 Güvenlik | Çarpışmama ve sınırlar | `onboard/safety/` |
| WP6 Görev yöneticisi | Görev 1'in adım adım akışı | `onboard/core/`, `onboard/mission/dynamic_swarm.*`, `common/qr_mission.*` |
| WP7 Algılama | Kamerayla QR ve renkli alan | `onboard/vision/` |
| WP8 Birey çıkarma ve ekleme | Bir İHA'nın ayrılıp dönmesi | `onboard/mission/detach_rejoin.*` |
| WP9 Yarı otonom | Görev 2: joystick ile sürü | `onboard/mission/semi_auto.*`, `gcs/joystick.*` |
| WP10 Yer kontrol istasyonu | Bilgisayardaki arayüz | `gcs/` |

## Kodları yazma sırası

Başlamadan: Ubuntu 24.04 üzerinde PX4 SITL ve MAVSDK kurulu olmalı. Her adımın testi geçmeden
sonrakine geçilmez. `CMakeLists.txt` dosyaları her adımda gerektiği kadar doldurulur.

| Sıra | Yazılacaklar | Bitti sayılır |
| --- | --- | --- |
| 1 | `common/types.hpp`, `onboard/flight/vehicle.hpp`, `mavsdk_vehicle.*`, basit `onboard/apps/flight_main.cpp` | SITL'de tek İHA kalkıp iniyor |
| 2 | `common/geo.*`, `config.*`, `logger.*`, `config/*.jsonc`, `scripts/run_sitl.sh`, `tests/test_geo.cpp` | 3 İHA ortak koordinatta istenen noktalara gidiyor |
| 3 | `common/messages.*`, `link.hpp`, `udp_link.*`, `onboard/swarm/swarm_comm.*`, `world_model.*`, `onboard/core/drone_node.*` (ilk hali) | Her İHA diğerlerini görüyor, biri kapanınca fark ediyor |
| 4 | `onboard/formation/`, `tests/test_formation.cpp` | Ok başı, V ve çizgi uçuluyor |
| 5 | `onboard/safety/`, `px4/pixhawk248.params`, `tests/test_safety.cpp` | Kesişen rotalarda 3 m'nin altına inmiyorlar |
| 6 | `onboard/swarm/consensus.*`, `onboard/mission/semi_auto.*`, temel `gcs/` (pencere, komut, telemetri, joystick), `deploy/`, `tools/preflight_check.cpp` | Görev 2 simülasyonda tamam, ilk gerçek İHA denemesi |
| 7 | `sim/kinematic_vehicle.*`, `sim_link.*`, `swarm_sim.cpp`, `common/qr_mission.*`, `onboard/mission/dynamic_swarm.*` | Sahte QR'larla iki QR'lık rota bitiyor |
| 8 | `onboard/vision/`, `onboard/apps/vision_main.cpp`, `gcs/qr_panel.*`, `tools/generate_field.cpp` | Kamerayla QR okunup görev uygulanıyor |
| 9 | `onboard/mission/detach_rejoin.*` | Birey çıkarma ve ekleme çalışıyor |
| 10 | `gcs/map_view.*`, `gcs/log_replay.*` | Saha provaları kayıttan incelenebiliyor |

Bir istisna: Pi Zero 2W kararı 31 Ocak 2027'de verileceği için `onboard/vision/camera.*`,
`qr_detector.*`, `color_zone_detector.*` ve `tools/pi_benchmark.cpp` ilk deneme hâliyle Ocak'ta
(3-5. adımlarla birlikte) yazılır.

CI (GitHub Actions) henüz eklenmedi; kod yazılmaya başlayınca eklenecek.
