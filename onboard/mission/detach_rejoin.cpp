// onboard/mission/detach_rejoin.cpp
//
// NE YAPAR
//   Seçilen İHA'yı renkli alana indirir ve sürüye geri katar.
//
// NASIL YAPAR
//   Ayrıl, kayıtlı renkli alana git (ayrı tarama yok), görünüyorsa görüntüyle son yaklaşma,
//   in, disarm, bekle, arm, kalk, boş slota katıl. En geç sonraki QR görevinde sürüde olur;
//   sürü gerekirse onu bekler. 3'ten fazla İHA'da yerdeki yedek ayrılanın yerine katılır.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/mission/detach_rejoin.hpp
//   Kullandığı:
//     - onboard/formation/virtual_structure.hpp
//     - common/geo.hpp
