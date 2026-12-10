# scripts/run_sitl.sh
#
# NE YAPAR
#   Üç İHA'lık PX4 SITL ve Gazebo ortamını başlatır.
#
# NASIL YAPAR
#   Üç PX4 örneği ve her biri için bir kuzgun_flight (UDP 14540, 14541, 14542). Kapanırken
#   yalnızca kendi başlattığı süreçleri durdurur.
#
# İLİŞKİLİ DOSYALAR
#   Kullandığı:
#     - sim/gazebo/competition_field.sdf
#     - onboard/apps/flight_main.cpp
#     - config/drone.example.jsonc
