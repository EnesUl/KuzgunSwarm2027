# CMakeLists.txt
#
# NE YAPAR
#   Bütün hedefleri tek yerden derleyen üst CMake dosyası.
#
# NASIL YAPAR
#   C++17. ONBOARD, GCS, SIM, TOOLS ve TESTS parçaları ayrı seçeneklerle açılıp kapatılır; Pi
#   derlemesi Qt istemez, YKİ derlemesi MAVSDK istemez. Testler için AddressSanitizer seçeneği
#   sunar.
#
# İLİŞKİLİ DOSYALAR
#   Kullandığı:
#     - cmake/Dependencies.cmake
#     - common/CMakeLists.txt
#     - onboard/CMakeLists.txt
#     - gcs/CMakeLists.txt
#     - sim/CMakeLists.txt
#     - tools/CMakeLists.txt
#     - tests/CMakeLists.txt
#   Onu kullanan:
#     - scripts/build.sh
#     - scripts/cross_build.sh
