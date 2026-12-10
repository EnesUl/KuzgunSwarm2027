# scripts/deploy.sh
#
# NE YAPAR
#   Derlenen programları üç Pi'ye yükler.
#
# NASIL YAPAR
#   ssh ve scp ile programları ve ortak ayarları kopyalar, servisleri yeniden başlatır; her
#   kartın kendi drone.jsonc dosyasına dokunmaz.
#
# İLİŞKİLİ DOSYALAR
#   Kullandığı:
#     - scripts/cross_build.sh
#     - deploy/kuzgun-flight.service
#     - deploy/kuzgun-vision.service
