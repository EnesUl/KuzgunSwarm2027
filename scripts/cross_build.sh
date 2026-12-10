# scripts/cross_build.sh
#
# NE YAPAR
#   Pi için arm64 derleme.
#
# NASIL YAPAR
#   Docker imajı içinde araç zinciri dosyasıyla derler, çıktıyı build-arm64/ altına koyar.
#
# İLİŞKİLİ DOSYALAR
#   Kullandığı:
#     - docker/Dockerfile.cross
#     - cmake/aarch64-toolchain.cmake
#     - CMakeLists.txt
#   Onu kullanan:
#     - scripts/deploy.sh
