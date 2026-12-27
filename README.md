<div align="center">

<img src="icon.png" width="96" alt="Program simgesi">

# Kingdom Two Crowns Trainer

**Türkçe** | [English](README.en.md)

Altın, elmas ve binek için hafif, Türkçe ve İngilizce arayüzlü trainer

![Platform](https://img.shields.io/badge/platform-Windows%2064--bit-0078D6)
![Sürüm](https://img.shields.io/badge/s%C3%BCr%C3%BCm-1.8-F2B83B)
![Oyun](https://img.shields.io/badge/oyun-Steam%20s%C3%BCr%C3%BCm%C3%BC-1b2838)

[**Son sürümü indir**](https://github.com/popmarley/kingdom-two-crowns-trainer/releases/latest)

<img src="ekran.png" width="760" alt="Program penceresi">

</div>

## Özellikler

- **Altın ve elmas:** Keseyi tek tuşla belirlediğin miktara tamamlar.
- **Binek hızı:** %50 ile %300 arasında ayarlanır.
- **Bitmeyen binek enerjisi:** Tek tuşla açılıp kapanır.
- **Anında inşaat:** Duvar, kule ve merkez gibi yapıların inşaatı ve yükseltmesi beklemeden biter.
- **Başarımlar:** Ana oyun, Norse Lands ve Dead Lands başarımlarının durumunu ve şartlarını gösterir, seçtiğini açar.
- **Değiştirilebilir tuşlar:** F1–F12 arasından seçilir, ayarlar kaydedilir.
- **Türkçe ve İngilizce:** Dil, penceredeki TR / EN düğmesiyle değiştirilir. İlk açılışta Windows diline göre seçilir.
- **Sesli geri bildirim:** Ses seviyesi ayarlanabilir veya kapatılabilir.
- **Sürüm kontrolü:** Yeni sürüm çıktığında pencerede haber verir.

## Gereksinimler

| | |
|---|---|
| İşletim sistemi | **Şu an yalnızca Windows** (64 bit) |
| Oyun | Kingdom Two Crowns, Steam sürümü |
| Yetki | Normalde yönetici izni gerekmez. Oyun yönetici olarak çalışıyorsa trainer da öyle çalıştırılmalıdır |

macOS, Linux, Steam Deck ve konsol sürümleri desteklenmez.

## Kurulum

1. [Releases](https://github.com/popmarley/kingdom-two-crowns-trainer/releases/latest) sayfasından `KingdomTwoCrownsTrainer.exe` dosyasını indir.
2. Dosyayı aç. Oyuna bağlanamazsa programı kapat, dosyaya sağ tıkla ve **Yönetici olarak çalıştır** seçeneğini seç.
3. Oyunu aç ve bir adaya gir. Pencerede "Oyun bağlı" yazısını gördüğünde tuşlar hazırdır.

## Varsayılan tuşlar

| Tuş | İşlev |
|:---:|---|
| `F6` | Altını doldurur |
| `F7` | Elması doldurur |
| `F8` | Binek hızını %10 azaltır |
| `F9` | Binek hızını %10 artırır |
| `F10` | Bitmeyen binek enerjisini açar / kapatır |
| `F11` | Anında inşaatı açar / kapatır |

Bir tuşu değiştirmek için penceredeki tuşa tıkla, ardından yeni tuşa bas.

## Başarımlar

Bir adadayken **Başarımlar** sekmesini aç, istediğin başarımda **Aç** düğmesine bas ve onayla. Başarım, oyunun kendi sistemiyle Steam'e bildirilir. Kayıt dosyan değişmez. **Açılan başarım trainer ile geri alınamaz.**

## Sık sorulan sorular

**Windows veya antivirüs uyarı veriyor, neden?**
Program dijital olarak imzalı değildir ve oyuna dışarıdan bağlanır. Bu iki durum uyarıya yol açabilir. Kaynak kodu bu sayfada açıktır, istersen kendin derleyebilirsin.

**Online oyunda çalışıyor mu?**
Altın, elmas, hız ve enerji yalnızca kendi karakterini etkiler. Anında inşaat bütün adada geçerlidir ve yalnızca oyunu kuran kişide çalışır. Birlikte oynadığın kişinin bilgisi olsun. Çok yüksek hızda karakterin karşı tarafta takılarak görünebilir.

**Ban riski var mı?**
Kingdom Two Crowns'ın Steam sayfasında VAC veya başka bir hile koruması belirtilmiyor. Yine de hiçbir trainer için kesin güvence verilemez, oyun banı kararı yapımcıya aittir. **CS2 gibi VAC korumalı bir oyuna girmeden önce trainer'ı mutlaka kapat.** Açtığın başarımlar Steam profilinde tarih ve saatiyle görünür.

**Oyun dosyalarını değiştiriyor mu?**
Hayır. Program kapatıldığında hız ve enerji normale döner.

**İnternete bağlanıyor mu?**
Açılışta bir kez GitHub'dan son sürüm numarasını okur. Kendiliğinden dosya indirmez.

**Oyun güncellendi, çalışmıyor.**
Oyun güncellemeleri uyumluluğu bozabilir. Yeni sürüm için Releases sayfasını kontrol et veya Issues bölümünden bildir.

## Kaynaktan derleme

mingw-w64 kurulu bir sistemde:

```sh
sh derle.sh
```

| Dosya | İçerik |
|---|---|
| `main.cpp` | Arayüz, tuşlar ve sürüm kontrolü |
| `basarim.h` | Başarım listesi |
| `hook.c` | Oyunla iletişim kuran bölüm |
| `r.rc`, `m.xml` | Program kaynakları ve bildirim dosyası |

## Dosya doğrulama

Sürüm 1.8 `KingdomTwoCrownsTrainer.exe` SHA-256:

```
8fafeec180f93e3d5cac42578efa8ee88194612010184dd6b787004317d85a2e
```

## Yasal uyarı

Bu proje hayran yapımıdır. Oyunun geliştiricisi ve yayıncısıyla bağlantısı yoktur. Kingdom Two Crowns adı ve tüm hakları sahiplerine aittir. Kullanım sorumluluğu kullanıcıya aittir.

---

<div align="center">Geliştirici: <a href="https://github.com/popmarley">Pop Marley</a></div>
