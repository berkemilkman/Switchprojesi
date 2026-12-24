# Dread Harita

Modlu Switch'te çalışan küçük bir modül. Metroid Dread (2.1.0) haritasını ve Samus'un konumunu
iPad tarayıcısında gösterir. Deneysel: gerçek cihazda henüz test edilmedi.

## Kurulum
1. Releases sayfasından `dreadmap.zip` indir ve aç.
2. İçindeki `atmosphere` klasörünü FTP ile SD kartın köküne kopyala (birleştir).
3. Switch'i yeniden başlat.
4. iPad aynı Wi-Fi'deyken Safari'de `http://SWITCH_IP:8080` aç.

## Kaldırma
`/atmosphere/contents/4200000000D4EAD0` klasörünü sil ve yeniden başlat.

## Lisans
GPL-3.0. Bellek adresleri [eden-duo-companions](https://github.com/catmona/eden-duo-companions) projesinden.

## Oyun görünümlü harita
Kendi oyununuzdan `packs/system/system.pkg` dosyasını (2.1.0 güncellemesindeki) çıkarıp
`/config/dreadmap/system.pkg` olarak SD karta koyun. Oyun dosyaları bu repoya eklenmez.
Oyunun gerçek ikonları `system.pkg` içinden okunur; içinde yoksa RomFS'ten
`textures/system/minimap/icons/icons.bctex` dosyasını da aynı klasöre koyun.
Dosya yoksa sayfa basit blok görünümünü gösterir.

Sayfa `web/index.html` içinde; değiştirdikten sonra `python3 tools/gen_page.py` çalıştırın.
