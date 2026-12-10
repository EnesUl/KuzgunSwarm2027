# deploy/pi_setup.sh
#
# NE YAPAR
#   Yeni bir Pi'yi uçuşa hazırlar.
#
# NASIL YAPAR
#   UART açma, Bluetooth'u kapatıp ana UART'ı verme, seri konsolu kapatma, kamera ve Wi-Fi
#   ayarı, çalışma zamanı paketleri, servisleri etkinleştirme.
#
# İLİŞKİLİ DOSYALAR
#   Kullandığı:
#     - deploy/kuzgun-flight.service
#     - deploy/kuzgun-vision.service
