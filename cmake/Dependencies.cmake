# cmake/Dependencies.cmake
#
# NE YAPAR
#   Dış bağımlılıkları tek yerde bulur ve sürümlerini denetler.
#
# NASIL YAPAR
#   MAVSDK 4.x, OpenCV, nlohmann/json, GoogleTest, Qt 6 ve SDL2 için find_package. Her
#   kütüphane yalnızca onu isteyen parça açıksa aranır.
#
# İLİŞKİLİ DOSYALAR
#   Onu kullanan:
#     - CMakeLists.txt
