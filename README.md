# Saat24

Windows ve Mac için 24 saat gösteren, iki kollu analog masaüstü saati. Akrep günde bir tur atar. Kadranın içi, seçilen şehrin o günkü gün doğumu ve batımına göre gündüz ve gece olarak ikiye ayrılır.

![Saat24 çalışırken](saat24.gif)

[Videoyu aç](saat24.mp4)

Kurulum ve internet gerektirmez. Alt+Tab (Mac'te Cmd+Tab) listesinde, görev çubuğunda ve Dock'ta görünmez.

## Nasıl okunur

- **Turuncu kol** saati gösterir ve günde bir tur atar. **Beyaz kol** dakikadır.
- **Çerçevedeki turuncu çember** günün geçen kısmıdır, turuncu kolla birlikte ilerler.
- **Siyah alan** gece, **gri alan** gündüzdür. Kışın siyah, yazın gri alan büyür.
- **Turuncu nokta** saniyedir.

## İndirme

| Bilgisayar | Dosya |
|---|---|
| Windows | [Saat24.exe](https://github.com/ozpeynirci/saat24/raw/main/Saat24.exe) |
| Mac (macOS 13 ve sonrası) | [Saat24-mac.zip](https://github.com/ozpeynirci/saat24/raw/main/Saat24-mac.zip) |

### Mac'te ilk açılış

1. Zip dosyasını açın, `Saat24` uygulamasını **Uygulamalar** klasörüne sürükleyin.
2. Çift tıklayın. Uygulama Apple'a kayıtlı olmadığı için macOS açmaz, uyarıyı **Bitti** ile kapatın.
3. **Sistem Ayarları → Gizlilik ve Güvenlik** sayfasının altında Saat24 için **Yine de Aç**'a basın. Bu yalnızca ilk açılışta gerekir.

## Kullanım

Windows'ta `Saat24.exe` dosyasını indirip çalıştırın. Dosya imzasız olduğu için Windows ilk açılışta uyarı verebilir.

- **Sağ tık:** renk, gündüz-gece çizgisi, saniye (yok, sekmeli, akıcı), şehir, boyut, opaklık ve diğer ayarlar. Seçeneğin üzerine gelince saat önizleme gösterir.
- **Fare tekerleği:** boyut. **Ctrl + tekerlek** (Mac'te **Option + tekerlek**): opaklık.
- **Sürükleme:** saati taşır.
- **Windows ile başlat** (Mac'te **Mac açılınca başlat**): sağ tık menüsünde işaretleyin, saat bilgisayar açılınca kendiliğinden gelir. Windows'ta exe dosyasını taşırsanız bir kez elle açmanız yeter.

Windows'ta ayarlar `%APPDATA%\Saat24\ayar.ini` dosyasında tutulur.

## Derleme

**Windows:** Visual Studio'nun "Desktop development with C++" bileşeni kuruluyken `derle.bat` dosyasını çalıştırın. Kod tek dosyadır (`Saat24.cpp`, Win32 ve GDI+).

**Mac:** Xcode komut satırı araçları kuruluyken `mac/derle.sh` dosyasını çalıştırın. Kod tek dosyadır (`mac/Saat24.swift`).
