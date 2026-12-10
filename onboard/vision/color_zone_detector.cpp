// onboard/vision/color_zone_detector.cpp
//
// NE YAPAR
//   Karede kırmızı ve mavi daireleri bulur.
//
// NASIL YAPAR
//   HSV eşikleme (kırmızı için iki ton aralığı), morfolojik temizlik, daire biçimi ve irtifaya
//   göre beklenen boyut (yarıçap 1 m) kontrolü. Eşikler sahada ayarlanır.
//
// İLİŞKİLİ DOSYALAR
//   Eşi: onboard/vision/color_zone_detector.hpp
//   Kullandığı:
//     - common/config.hpp
