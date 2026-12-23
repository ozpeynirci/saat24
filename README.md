# Saat24

Windows için 24 saat gösteren, iki kollu analog masaüstü saati. Akrep günde bir tur atar. Kadranın içi, seçilen şehrin o günkü gün doğumu ve batımına göre gündüz ve gece olarak ikiye ayrılır.

![Saat24 çalışırken](saat24.gif)

[Videoyu aç](saat24.mp4)

Kurulum ve internet gerektirmez. Alt+Tab listesinde ve görev çubuğunda görünmez.

## Nasıl okunur

- **Turuncu kol** saati gösterir ve günde bir tur atar. **Beyaz kol** dakikadır.
- **Çerçevedeki turuncu çember** günün geçen kısmıdır, turuncu kolla birlikte ilerler.
- **Siyah alan** gece, **gri alan** gündüzdür. Kışın siyah, yazın gri alan büyür.
- **Turuncu nokta** saniyedir.

## Kullanım

`Saat24.exe` dosyasını indirip çalıştırın. Dosya imzasız olduğu için Windows ilk açılışta uyarı verebilir.

- **Sağ tık:** renk, gündüz-gece çizgisi, saniye (yok, sekmeli, akıcı), şehir, boyut, opaklık ve diğer ayarlar. Seçeneğin üzerine gelince saat önizleme gösterir.
- **Fare tekerleği:** boyut. **Ctrl + tekerlek:** opaklık.
- **Sürükleme:** saati taşır.
- **Windows ile başlat:** sağ tık menüsünde işaretleyin, saat bilgisayar açılınca kendiliğinden gelir. Exe dosyasını taşırsanız bir kez elle açmanız yeter.

Ayarlar `%APPDATA%\Saat24\ayar.ini` dosyasında tutulur.

## Derleme

Visual Studio'nun "Desktop development with C++" bileşeni kuruluyken `derle.bat` dosyasını çalıştırın. Kod tek dosyadır (`Saat24.cpp`, Win32 ve GDI+).
