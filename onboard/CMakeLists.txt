# onboard/CMakeLists.txt
#
# NE YAPAR
#   Raspberry Pi üzerinde çalışan yazılımı derler.
#
# NASIL YAPAR
#   Üç hedef: kuzgun_core (MAVSDK ve OpenCV'siz sürü mantığı; testler ve simülasyon da
#   kullanır), kuzgun_flight (core ve MAVSDK), kuzgun_vision (OpenCV ve GStreamer).
#
# İLİŞKİLİ DOSYALAR
#   Onu kullanan:
#     - CMakeLists.txt
