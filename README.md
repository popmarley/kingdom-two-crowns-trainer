<div align="center">

<img src="icon.png" width="96" alt="Kingdom Altın simgesi">

# Kingdom Two Crowns Trainer

**Kingdom Altın**: altın, elmas ve binek için hafif, Türkçe arayüzlü trainer

![Platform](https://img.shields.io/badge/platform-Windows%2064--bit-0078D6)
![Sürüm](https://img.shields.io/badge/s%C3%BCr%C3%BCm-1.5-F2B83B)
![Oyun](https://img.shields.io/badge/oyun-Steam%20s%C3%BCr%C3%BCm%C3%BC-1b2838)

[**Son sürümü indir**](https://github.com/popmarley/kingdom-two-crowns-trainer/releases/latest)

<img src="ekran.png" width="420" alt="Program penceresi">

</div>

## Özellikler

- **Altın ve elmas:** Keseyi tek tuşla belirlediğin miktara tamamlar.
- **Binek hızı:** %50 ile %300 arasında ayarlanır.
- **Bitmeyen binek enerjisi:** Tek tuşla açılıp kapanır.
- **Değiştirilebilir tuşlar:** F1–F12 arasından seçilir, ayarlar kaydedilir.
- **Sesli geri bildirim:** Ses seviyesi ayarlanabilir veya kapatılabilir.
- **Sürüm kontrolü:** Yeni sürüm çıktığında pencerede haber verir.

## Gereksinimler

| | |
|---|---|
| İşletim sistemi | **Şu an yalnızca Windows** (64 bit) |
| Oyun | Kingdom Two Crowns, Steam sürümü |
| Yetki | Program **yönetici olarak çalıştırılmalıdır** |

macOS, Linux, Steam Deck ve konsol sürümleri desteklenmez.

## Kurulum

1. [Releases](https://github.com/popmarley/kingdom-two-crowns-trainer/releases/latest) sayfasından `KingdomAltin.exe` dosyasını indir.
2. Dosyaya sağ tıkla ve **Yönetici olarak çalıştır** seçeneğini seç.
3. Oyunu aç ve bir adaya gir. Pencerede "Oyun bağlı" yazısını gördüğünde tuşlar hazırdır.

Her seferinde sağ tıklamamak için: dosyaya sağ tıkla → Özellikler → Uyumluluk → **Bu programı yönetici olarak çalıştır**.

## Varsayılan tuşlar

| Tuş | İşlev |
|:---:|---|
| `F6` | Altını doldurur |
| `F7` | Elması doldurur |
| `F8` | Binek hızını %10 azaltır |
| `F9` | Binek hızını %10 artırır |
| `F10` | Bitmeyen binek enerjisini açar / kapatır |

Bir tuşu değiştirmek için penceredeki tuşa tıkla, ardından yeni tuşa bas.

## Sık sorulan sorular

**Windows veya antivirüs uyarı veriyor, neden?**
Program dijital olarak imzalı değildir ve oyuna dışarıdan bağlanır. Bu iki durum uyarıya yol açabilir. Kaynak kodu bu sayfada açıktır, istersen kendin derleyebilirsin.

**Online oyunda çalışıyor mu?**
Yalnızca kendi karakterini etkiler. Birlikte oynadığın kişinin bilgisi olsun. Çok yüksek hızda karakterin karşı tarafta takılarak görünebilir.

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
| `hook.c` | Oyunla iletişim kuran bölüm |
| `r.rc`, `m.xml` | Program kaynakları ve bildirim dosyası |

## Dosya doğrulama

Sürüm 1.5 `KingdomAltin.exe` SHA-256:

```
cd136992b3c38a4c3e281aa6d932282cab3eee6080e402dea3aeebce4129aeb0
```

## Yasal uyarı

Bu proje hayran yapımıdır. Oyunun geliştiricisi ve yayıncısıyla bağlantısı yoktur. Kingdom Two Crowns adı ve tüm hakları sahiplerine aittir. Kullanım sorumluluğu kullanıcıya aittir.

---

<div align="center">Geliştirici: <a href="https://github.com/popmarley">Pop Marley</a></div>
