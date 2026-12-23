// Saat24: 24 saatlik, iki kollu masaüstü saati. Win32 + GDI+, kurulum ve internet gerektirmez.
// Derleme (Developer Command Prompt for VS): cl /utf-8 /std:c++17 /O2 /MT /EHsc Saat24.cpp
// Ayarlar: %APPDATA%\Saat24\ayar.ini
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#include <windows.h>
#include <windowsx.h>
#include <objidl.h>
#include <shlobj.h>
#include <algorithm>
using std::min; using std::max;
#include <gdiplus.h>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>
using namespace Gdiplus;
#ifdef _MSC_VER
#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "ole32.lib")
#endif

struct Renk { const wchar_t* ad; DWORD kadran, yazi, soluk, vurgu, gunduz, gece, akrep; };
static const Renk RENKLER[] = {
  {L"Kehribar",   0x2a2624, 0xf4f1ec, 0x98928c, 0xf0a00c, 0x6c6b67, 0x151211, 0xf0a00c},
  {L"Neon yeşil", 0x2a2624, 0xf4f1ec, 0x98928c, 0x3fe022, 0x6c6b67, 0x151211, 0x3fe022},
  {L"Güneş",      0x2c2624, 0xfbf3e6, 0xa3968c, 0xf0a020, 0xee9d1c, 0x15110f, 0xf6dfb8},
  {L"Mavi",       0x1c2126, 0xf1f5f8, 0x8b99a6, 0xf0a020, 0x2c72b3, 0x0f1215, 0xf0a020},
  {L"Kar",        0xf5f5f3, 0x26282a, 0x7c8082, 0xcf2f2b, 0xffffff, 0xc2c5c4, 0xcf2f2b},
  {L"Zeytin",     0xf3ece0, 0x1d1f17, 0x77755f, 0x56652a, 0xfffaf1, 0x9aa673, 0x56652a},
  {L"Gece",       0x1f2325, 0xf1efe9, 0x8d9494, 0xff7a4d, 0x4a7088, 0x0f1316, 0xff7a4d},
  {L"Taş",        0xf3f1eb, 0x24282a, 0x77766f, 0xc63d17, 0xbfdce8, 0x46525e, 0xc63d17},
  {L"Orman",      0x1d3f32, 0xf3f0e2, 0x93ad9d, 0xf3c64b, 0x5b8f70, 0x0f261d, 0xf3c64b},
  {L"Kil",        0xa94a2b, 0xfff4ea, 0xe9b59d, 0xffd98a, 0xd98256, 0x5f2414, 0xffd98a},
  {L"Turuncu",    0xea5b0c, 0xffffff, 0xffc5a1, 0x1f1a17, 0xff9a4d, 0x872e05, 0x1f1a17},
};
struct Sehir { const wchar_t* ad; double en, boy; };
static const Sehir SEHIRLER[] = {
  {L"Adana", 37.00, 35.32}, {L"Ankara", 39.93, 32.86}, {L"Antalya", 36.89, 30.70}, {L"Bursa", 40.19, 29.06},
  {L"Çanakkale", 40.15, 26.41}, {L"Diyarbakır", 37.91, 40.24}, {L"Erzurum", 39.90, 41.27}, {L"İstanbul", 41.01, 28.98},
  {L"İzmir", 38.42, 27.14}, {L"Konya", 37.87, 32.48}, {L"Trabzon", 41.00, 39.72}, {L"Van", 38.49, 43.38},
};
static const wchar_t* CIZGILER[] = {L"Yok", L"6-18", L"Yerel saat"}; static const wchar_t* SANIYELER[] = {L"Yok", L"Sekmeli", L"Akıcı"};
static const int BOYUTLAR[] = {160, 200, 240, 280, 340, 400, 460, 520}, OPAKLAR[] = {100, 90, 80, 70, 60, 50, 40, 30};
template <class T, int N> constexpr int adet(T (&)[N]) { return N; }

struct Ayar { int renk = 0, cizgi = 2, sehir = 8, boyut = 280, opak = 100, ustte = 0, hepsi = 0, oniki = 0, nokta = 0; };
static Ayar ayar, onizleme;       // onizleme: menüde üzerine gelinen seçenek
static bool onizle = false, menude = false;
static POINT menuOrta;             // menü açılırken saatin ortası: önizlemeler hep buna göre yerleşir
static HWND pencere;
static std::wstring dosya;
static HANDLE tekKopya;
enum { WM_MENU = WM_APP + 1 };
enum { M_RENK = 100, M_CIZGI = 200, M_SEHIR = 300, M_BOYUT = 400, M_OPAK = 500, M_NOKTA = 550, M_USTTE = 600, M_HEPSI, M_ONIKI, M_BASLAT, M_KAPAT };

// ---------- Ayar dosyası ----------
static int oku(const wchar_t* ad, int v, int az, int cok) { int n = GetPrivateProfileIntW(L"Saat", ad, v, dosya.c_str()); return n < az || n > cok ? v : n; }
static void yaz(const wchar_t* ad, int v) { WritePrivateProfileStringW(L"Saat", ad, std::to_wstring(v).c_str(), dosya.c_str()); }
static void ayarOku() {
  wchar_t yol[MAX_PATH] = L"";
  if (SHGetFolderPathW(nullptr, CSIDL_APPDATA, nullptr, 0, yol) != S_OK) GetTempPathW(MAX_PATH, yol);
  std::wstring klasor = std::wstring(yol) + L"\\Saat24";
  CreateDirectoryW(klasor.c_str(), nullptr);
  dosya = klasor + L"\\ayar.ini";
  ayar.renk = oku(L"renk", 0, 0, adet(RENKLER) - 1); ayar.cizgi = oku(L"cizgi", 2, 0, 2); ayar.sehir = oku(L"sehir", 8, 0, adet(SEHIRLER) - 1);
  ayar.boyut = oku(L"boyut", 280, 120, 800); ayar.opak = oku(L"opak", 100, 20, 100);
  ayar.ustte = oku(L"ustte", 0, 0, 1); ayar.hepsi = oku(L"hepsi", 0, 0, 1); ayar.oniki = oku(L"oniki", 0, 0, 1); ayar.nokta = oku(L"nokta", 0, 0, 2);
}
static void ayarYaz() {
  yaz(L"renk", ayar.renk); yaz(L"cizgi", ayar.cizgi); yaz(L"sehir", ayar.sehir); yaz(L"boyut", ayar.boyut); yaz(L"opak", ayar.opak);
  yaz(L"ustte", ayar.ustte); yaz(L"hepsi", ayar.hepsi); yaz(L"oniki", ayar.oniki); yaz(L"nokta", ayar.nokta);
  RECT r; if (pencere && GetWindowRect(pencere, &r)) { yaz(L"x", r.left); yaz(L"y", r.top); yaz(L"yer", 1); }
}

// ---------- Windows ile başlat ----------
// Yalnız bu kullanıcı için, yönetici izni gerekmez. Görev Yöneticisi > Başlangıç'ta "Saat24" olarak görünür;
// oradan kapatılırsa Windows bunu ONAY anahtarına yazar (ilk baytı tek sayı), menüdeki işaret de ona uyar.
static const wchar_t* BASLAT = L"Software\\Microsoft\\Windows\\CurrentVersion\\Run";
static const wchar_t* ONAY = L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\StartupApproved\\Run";
static std::wstring baslatKaydi() {
  wchar_t v[1024] = L""; DWORD b = sizeof(v);
  return RegGetValueW(HKEY_CURRENT_USER, BASLAT, L"Saat24", RRF_RT_REG_SZ, nullptr, v, &b) == ERROR_SUCCESS ? v : L"";
}
static bool baslatAcik() {
  if (baslatKaydi().empty()) return false;
  BYTE v[64] = {}; DWORD b = sizeof(v);
  return RegGetValueW(HKEY_CURRENT_USER, ONAY, L"Saat24", RRF_RT_REG_BINARY, nullptr, v, &b) != ERROR_SUCCESS || !(v[0] & 1);
}
static bool baslatYaz() {
  wchar_t yol[1000]; DWORD n = GetModuleFileNameW(nullptr, yol, 1000); if (!n || n >= 1000) return false;
  std::wstring k = L"\"" + std::wstring(yol) + L"\"";
  return k == baslatKaydi() || RegSetKeyValueW(HKEY_CURRENT_USER, BASLAT, L"Saat24", REG_SZ, k.c_str(), (DWORD)((k.size() + 1) * sizeof(wchar_t))) == ERROR_SUCCESS;
}
static void baslatDegistir() {
  bool ac = !baslatAcik();
  LSTATUS e = RegDeleteKeyValueW(HKEY_CURRENT_USER, ONAY, L"Saat24"); (void)e; // yoksa sorun değil
  bool oldu = ac ? baslatYaz() : RegDeleteKeyValueW(HKEY_CURRENT_USER, BASLAT, L"Saat24") == ERROR_SUCCESS;
  if (!oldu) MessageBoxW(pencere, L"Başlangıç ayarı değiştirilemedi.", L"Saat24", MB_OK | MB_ICONWARNING);
}

// ---------- Güneş (NOAA yaklaşık denklemi) ----------
static const double PI = 3.14159265358979323846;
static double yerelDakika(int yil, int ay, int gun, double utcDk) {
  SYSTEMTIME s = {}; s.wYear = (WORD)yil; s.wMonth = (WORD)ay; s.wDay = (WORD)gun;
  FILETIME f; SystemTimeToFileTime(&s, &f);
  ULARGE_INTEGER u; u.LowPart = f.dwLowDateTime; u.HighPart = f.dwHighDateTime;
  u.QuadPart = (ULONGLONG)((LONGLONG)u.QuadPart + (LONGLONG)(utcDk * 600000000.0));
  f.dwLowDateTime = u.LowPart; f.dwHighDateTime = u.HighPart;
  SYSTEMTIME a, b; FileTimeToSystemTime(&f, &a); SystemTimeToTzSpecificLocalTime(nullptr, &a, &b);
  return b.wHour * 60 + b.wMinute + b.wSecond / 60.0;
}
static void gunes(const SYSTEMTIME& n, const Sehir& c, double& dogus, double& batis) {
  static const int once[] = {0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334};
  bool artik = (n.wYear % 4 == 0 && n.wYear % 100) || n.wYear % 400 == 0;
  int gun = once[n.wMonth - 1] + n.wDay - 1 + (artik && n.wMonth > 2);
  double g = 2 * PI / 365 * gun, r = PI / 180;
  double zd = 229.18 * (.000075 + .001868 * cos(g) - .032077 * sin(g) - .014615 * cos(2 * g) - .040849 * sin(2 * g));
  double e = .006918 - .399912 * cos(g) + .070257 * sin(g) - .006758 * cos(2 * g) + .000907 * sin(2 * g) - .002697 * cos(3 * g) + .00148 * sin(3 * g);
  double y = acos(cos(90.833 * r) / (cos(c.en * r) * cos(e)) - tan(c.en * r) * tan(e)) / r;
  dogus = yerelDakika(n.wYear, n.wMonth, n.wDay, 720 - 4 * (c.boy + y) - zd);
  batis = yerelDakika(n.wYear, n.wMonth, n.wDay, 720 - 4 * (c.boy - y) - zd);
}

// ---------- Çizim (ölçüler 400x400 tuvale göre) ----------
// Üç katman: kadran (ayar ya da gün değişince), kollar (saniyede bir), saniye noktası (her kare).
// Kadran SS kat büyük çizilip küçültülür; kollar ve yay her pikselin şekle uzaklığından hesaplanır.
static Color renk(DWORD c, BYTE a = 255) { return Color(a, (BYTE)(c >> 16), (BYTE)(c >> 8), (BYTE)c); }
static PointF nokta(double aci, double u) { double t = aci * PI / 180; return PointF((REAL)(200 + u * sin(t)), (REAL)(200 - u * cos(t))); }
static void daire(Graphics& g, double r, Color c) { SolidBrush b(c); g.FillEllipse(&b, (REAL)(200 - r), (REAL)(200 - r), (REAL)(2 * r), (REAL)(2 * r)); }
static void cizgi(Graphics& g, double aci, double a, double b, double w, Color c) { Pen p(c, (REAL)w); PointF s = nokta(aci, a), e = nokta(aci, b); g.DrawLine(&p, s, e); }

static void kadranCiz(Graphics& g, const Ayar& a, const SYSTEMTIME& n) {
  const Renk& c = RENKLER[a.renk];
  double kay = a.oniki ? 180 : 0;
  daire(g, 199, renk(c.kadran));
  { Pen iz(renk(c.soluk, 77), 4); g.DrawEllipse(&iz, 10.f, 10.f, 380.f, 380.f); }
  if (a.cizgi) {
    double d = 360, b = 1080; if (a.cizgi == 2) gunes(n, SEHIRLER[a.sehir], d, b);
    daire(g, 109, renk(c.gece));
    GraphicsPath yol; yol.AddArc(91.f, 91.f, 218.f, 218.f, (REAL)(d / 4 + kay - 90), (REAL)((b - d) / 4)); yol.CloseFigure();
    SolidBrush f(renk(c.gunduz)); g.FillPath(&f, &yol);
  }
  for (int i = 0; i < 60; i++) i % 5 ? cizgi(g, i * 6, 173.5, 178, 1.3, renk(c.soluk)) : cizgi(g, i * 6, 169, 178, 2.4, renk(c.yazi));
  for (int i = 0; i < 96; i++) i % 4 ? cizgi(g, i * 3.75, 116, 121, 1.1, renk(c.soluk)) : cizgi(g, i * 3.75, 112, 121, 2, renk(c.yazi));
  FontFamily yari(L"Segoe UI Semilight"), duz(L"Segoe UI"); const FontFamily* aile = yari.IsAvailable() ? &yari : duz.IsAvailable() ? &duz : FontFamily::GenericSansSerif();
  StringFormat bicim(StringFormat::GenericTypographic()); SolidBrush y(renk(c.yazi));
  for (int h = 0; h < 24; h++) if (a.hepsi || h % 2 == 0) { // yazıyı çizgi olarak al: gerçek ortasından yerleşir, her boyda pürüzsüz
    PointF p = nokta(h * 15 + kay, 145); std::wstring s = std::to_wstring(h ? h : 24);
    GraphicsPath yol; yol.AddString(s.c_str(), -1, aile, FontStyleRegular, a.hepsi ? 18.f : 23.f, PointF(0, 0), &bicim);
    RectF k; yol.GetBounds(&k); Matrix m; m.Translate(p.X - k.X - k.Width / 2, p.Y - k.Y - k.Height / 2); yol.Transform(&m);
    g.FillPath(&y, &yol);
  }
}

typedef std::vector<BYTE> Katman; // b x b piksel, BGRA, saydamlıkla çarpılmış
static void kadranKatmani(Katman& k, int b, const Ayar& a, const SYSTEMTIME& n) {
  int ss = max(2, min(8, 3200 / b)); int B = b * ss;
  std::vector<BYTE> buyuk((size_t)B * B * 4, 0);
  { Bitmap tuval(B, B, B * 4, PixelFormat32bppPARGB, buyuk.data()); Graphics g(&tuval);
    g.SetSmoothingMode(SmoothingModeAntiAlias); g.SetPixelOffsetMode(PixelOffsetModeHalf); g.ScaleTransform(B / 400.f, B / 400.f);
    kadranCiz(g, a, n); g.Flush(FlushIntentionSync); }
  k.resize((size_t)b * b * 4);
  std::vector<unsigned> top((size_t)b * 4); const unsigned bol = ss * ss;
  for (int y = 0; y < b; y++) {
    std::fill(top.begin(), top.end(), 0u);
    for (int j = 0; j < ss; j++) { const BYTE* s = &buyuk[(size_t)(y * ss + j) * B * 4];
      for (int x = 0; x < b; x++) for (int i = 0; i < ss; i++, s += 4) { unsigned* t = &top[(size_t)x * 4]; t[0] += s[0]; t[1] += s[1]; t[2] += s[2]; t[3] += s[3]; } }
    for (int i = 0; i < b * 4; i++) k[(size_t)y * b * 4 + i] = (BYTE)((top[i] + bol / 2) / bol);
  }
}
// uzaklik(x, y): 400'lük tuvalde şeklin kenarına uzaklık, içeride eksi
template <class F> static void boya(BYTE* px, int b, double x0, double y0, double x1, double y1, DWORD c, F uzaklik) {
  double o = b / 400.0; int l = max(0, (int)floor(x0 * o) - 1), t = max(0, (int)floor(y0 * o) - 1), sag = min(b, (int)ceil(x1 * o) + 1), alt = min(b, (int)ceil(y1 * o) + 1);
  int R = (c >> 16) & 255, G = (c >> 8) & 255, M = c & 255;
  for (int y = t; y < alt; y++) for (int x = l; x < sag; x++) {
    double k = 0.5 - uzaklik((x + .5) / o, (y + .5) / o) * o; if (k <= 0) continue;
    int a = k >= 1 ? 256 : (int)(k * 256 + .5); BYTE* p = px + ((size_t)y * b + x) * 4;
    p[0] = (BYTE)((M * a + p[0] * (256 - a)) >> 8); p[1] = (BYTE)((G * a + p[1] * (256 - a)) >> 8); p[2] = (BYTE)((R * a + p[2] * (256 - a)) >> 8); p[3] = (BYTE)((255 * a + p[3] * (256 - a)) >> 8);
  }
}
static void disk(BYTE* px, int b, double mx, double my, double r, DWORD c) { boya(px, b, mx - r, my - r, mx + r, my + r, c, [=](double x, double y) { return hypot(x - mx, y - my) - r; }); }
// Ucuna doğru incelen, uçları yuvarlak kol. ka, kb: kuyruktaki ve uçtaki yarıçap
static void kol(BYTE* px, int b, double aci, double kuyruk, double uc, double ka, double kb, DWORD c) {
  double t = aci * PI / 180, dx = sin(t), dy = -cos(t), ax = 200 - kuyruk * dx, ay = 200 - kuyruk * dy, ux = 200 + uc * dx, uy = 200 + uc * dy, boy = kuyruk + uc, e = (ka - kb) / boy, f = sqrt(1 - e * e), pay = ka + 1;
  boya(px, b, min(ax, ux) - pay, min(ay, uy) - pay, max(ax, ux) + pay, max(ay, uy) + pay, c, [=](double x, double y) {
    double u = (x - ax) * dx + (y - ay) * dy, v = fabs((y - ay) * dx - (x - ax) * dy), k = u * f - v * e;
    if (k < 0) return hypot(u, v) - ka;
    if (k > boy * f) return hypot(u - boy, v) - kb;
    return v * f + u * e - ka; });
}
static void yay(BYTE* px, int b, double bas, double derece, DWORD c) { // gün halkası: r 190, kalınlık 4
  double son = (bas + derece) * PI / 180, ilk = bas * PI / 180, ix = 200 + 190 * sin(ilk), iy = 200 - 190 * cos(ilk), sx = 200 + 190 * sin(son), sy = 200 - 190 * cos(son);
  boya(px, b, 7, 7, 393, 393, c, [=](double x, double y) {
    double q = (x - 200) * (x - 200) + (y - 200) * (y - 200); if (q < 184 * 184 || q > 196 * 196) return 9.0; // halkadan uzak
    double d = fabs(sqrt(q) - 190) - 2;
    double a = atan2(x - 200, 200 - y) * 180 / PI - bas; a -= 360 * floor(a / 360);
    return a <= derece ? d : min(hypot(x - ix, y - iy), hypot(x - sx, y - sy)) - 2; });
}

typedef UINT (WINAPI *DpiAl)(HWND);
static int dpi() {
  static DpiAl al = (DpiAl)(void*)GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow");
  if (al) { UINT v = al(pencere); if (v) return (int)v; }
  HDC d = GetDC(pencere); int v = GetDeviceCaps(d, LOGPIXELSX); ReleaseDC(pencere, d); return v ? v : 96;
}
static bool ayni(const Ayar& a, const Ayar& b) { return a.renk == b.renk && a.cizgi == b.cizgi && a.sehir == b.sehir && a.hepsi == b.hepsi && a.oniki == b.oniki; }
// Sekmeli saniye: yeni çizgiye atlar, hafifçe taşıp yerine oturur
static double sekme(double ms) { double t = ms / 260; return t >= 1 ? 1 : 1 - exp(-7 * t) * cos(13 * t) * (1 - t); }

// Saati saydam pencereye basar. merkez: boyut değişirken saatin ortası sabit kalsın
static void guncelle(bool merkez = false) {
  const Ayar& a = onizle ? onizleme : ayar; const Renk& c = RENKLER[a.renk];
  int b = MulDiv(a.boyut, dpi(), 96);
  RECT r; GetWindowRect(pencere, &r); POINT yer = {r.left, r.top}, sifir = {0, 0}; SIZE boy = {b, b};
  if (merkez) {
    POINT o = menude ? menuOrta : POINT{(r.left + r.right) / 2, (r.top + r.bottom) / 2};
    yer = {o.x - b / 2, o.y - b / 2};
    if (b != r.right - r.left) { // büyürken ekranın dışına taşma
      MONITORINFO m = {sizeof(m)}; GetMonitorInfoW(MonitorFromPoint(o, MONITOR_DEFAULTTONEAREST), &m);
      yer.x = max(m.rcWork.left, min(yer.x, m.rcWork.right - b)); yer.y = max(m.rcWork.top, min(yer.y, m.rcWork.bottom - b));
    }
  }
  static HDC hafiza; static HBITMAP resim; static BYTE* bit; static int resimBoy; // kareler arasında saklanır
  static Katman kadran, kollar; static Ayar kAyar; static int kBoy = 0, kGun = -1, kSaniye = -1;
  HDC ekran = GetDC(nullptr);
  if (!hafiza) hafiza = CreateCompatibleDC(ekran);
  if (resimBoy != b) {
    BITMAPINFO bi = {}; bi.bmiHeader.biSize = sizeof(bi.bmiHeader); bi.bmiHeader.biWidth = b; bi.bmiHeader.biHeight = -b; bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32;
    void* p = nullptr; HBITMAP yeni = CreateDIBSection(ekran, &bi, DIB_RGB_COLORS, &p, nullptr, 0);
    if (!yeni) { ReleaseDC(nullptr, ekran); return; }
    SelectObject(hafiza, yeni); if (resim) DeleteObject(resim); resim = yeni; bit = (BYTE*)p; resimBoy = b;
  }
  SYSTEMTIME n; GetLocalTime(&n); int saniye = n.wHour * 3600 + n.wMinute * 60 + n.wSecond, gun = n.wYear * 400 + n.wMonth * 32 + n.wDay;
  bool yeniKadran = kBoy != b || kGun != gun || !ayni(kAyar, a);
  if (yeniKadran) { kadranKatmani(kadran, b, a, n); kBoy = b; kGun = gun; kAyar = a; }
  if (yeniKadran || kSaniye != saniye) {
    kSaniye = saniye; kollar = kadran; BYTE* k = kollar.data(); double kay = a.oniki ? 180 : 0;
    yay(k, b, kay, saniye / 240.0, c.vurgu);
    kol(k, b, saniye / 240.0 + kay, 24, 105, 5, 4.2, c.kadran); kol(k, b, saniye / 240.0 + kay, 24, 105, 3.7, 2.9, c.akrep);
    kol(k, b, saniye % 3600 / 10.0, 34, 165, 3.7, 2.7, c.kadran); kol(k, b, saniye % 3600 / 10.0, 34, 165, 2.5, 1.5, c.yazi);
    disk(k, b, 200, 200, 7.5, c.yazi); disk(k, b, 200, 200, 2.8, c.kadran);
  }
  GdiFlush(); memcpy(bit, kollar.data(), (size_t)b * b * 4);
  if (a.nokta) {
    double s = a.nokta == 2 ? n.wSecond + n.wMilliseconds / 1000.0 : n.wSecond - 1 + sekme(n.wMilliseconds);
    PointF p = nokta(s * 6, 174); disk(bit, b, p.X, p.Y, 5, c.kadran); disk(bit, b, p.X, p.Y, 3.8, c.vurgu);
  }
  BLENDFUNCTION k = {AC_SRC_OVER, 0, (BYTE)(a.opak * 255 / 100), AC_SRC_ALPHA};
  UpdateLayeredWindow(pencere, ekran, &yer, &boy, hafiza, &sifir, 0, &k, ULW_ALPHA);
  ReleaseDC(nullptr, ekran);
}
// Sonraki kare: akışta saniyede ~30, sekmede yalnız atlama anında sık, yoksa saniye başında
static void kur() {
  SYSTEMTIME n; GetLocalTime(&n); int nk = (onizle ? onizleme : ayar).nokta;
  SetTimer(pencere, 1, nk == 2 ? 30 : nk == 1 && n.wMilliseconds < 270 ? 15 : 1003 - n.wMilliseconds, nullptr);
}
static void ustte() { SetWindowPos(pencere, ayar.ustte ? HWND_TOPMOST : HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE); }
// Saat tamamen ekran dışında kaldıysa en yakın ekrana al
static void ekranaAl() {
  RECT r; GetWindowRect(pencere, &r); POINT o = {(r.left + r.right) / 2, (r.top + r.bottom) / 2};
  if (MonitorFromPoint(o, MONITOR_DEFAULTTONULL)) return;
  MONITORINFO m = {sizeof(m)}; GetMonitorInfoW(MonitorFromPoint(o, MONITOR_DEFAULTTONEAREST), &m);
  SetWindowPos(pencere, nullptr, m.rcWork.right - (r.right - r.left) - 24, m.rcWork.top + 24, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

// ---------- Sağ tık menüsü ----------
static bool sec(Ayar& a, int id) {
  if (id >= M_RENK && id < M_RENK + adet(RENKLER)) a.renk = id - M_RENK;
  else if (id >= M_CIZGI && id < M_CIZGI + 3) a.cizgi = id - M_CIZGI;
  else if (id >= M_SEHIR && id < M_SEHIR + adet(SEHIRLER)) { a.sehir = id - M_SEHIR; a.cizgi = 2; }
  else if (id >= M_BOYUT && id < M_BOYUT + adet(BOYUTLAR)) a.boyut = BOYUTLAR[id - M_BOYUT];
  else if (id >= M_OPAK && id < M_OPAK + adet(OPAKLAR)) a.opak = OPAKLAR[id - M_OPAK];
  else if (id >= M_NOKTA && id < M_NOKTA + 3) a.nokta = id - M_NOKTA;
  else if (id == M_USTTE) a.ustte = !a.ustte; else if (id == M_HEPSI) a.hepsi = !a.hepsi;
  else if (id == M_ONIKI) a.oniki = !a.oniki;
  else return false;
  return true;
}
static void menuAc(POINT p) {
  HMENU m = CreatePopupMenu();
  auto alt = [&](const wchar_t* ad) { HMENU x = CreatePopupMenu(); AppendMenuW(m, MF_POPUP, (UINT_PTR)x, ad); return x; };
  auto oge = [](HMENU x, int id, const std::wstring& ad, bool secili) { AppendMenuW(x, MF_STRING | (secili ? MF_CHECKED : 0), id, ad.c_str()); };
  HMENU x = alt(L"Renk"); for (int i = 0; i < adet(RENKLER); i++) oge(x, M_RENK + i, RENKLER[i].ad, ayar.renk == i);
  x = alt(L"Gündüz-gece çizgisi"); for (int i = 0; i < 3; i++) oge(x, M_CIZGI + i, CIZGILER[i], ayar.cizgi == i);
  x = alt(L"Saniye"); for (int i = 0; i < 3; i++) oge(x, M_NOKTA + i, SANIYELER[i], ayar.nokta == i);
  x = alt(L"Şehir"); for (int i = 0; i < adet(SEHIRLER); i++) oge(x, M_SEHIR + i, SEHIRLER[i].ad, ayar.sehir == i);
  x = alt(L"Boyut"); for (int i = 0; i < adet(BOYUTLAR); i++) oge(x, M_BOYUT + i, std::to_wstring(BOYUTLAR[i]) + L" px", ayar.boyut == BOYUTLAR[i]);
  x = alt(L"Opaklık"); for (int i = 0; i < adet(OPAKLAR); i++) oge(x, M_OPAK + i, L"%" + std::to_wstring(OPAKLAR[i]), ayar.opak == OPAKLAR[i]);
  AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
  oge(m, M_USTTE, L"Her zaman üstte", ayar.ustte); oge(m, M_HEPSI, L"Bütün rakamlar", ayar.hepsi);
  oge(m, M_ONIKI, L"12 üstte, 24 altta", ayar.oniki);
  AppendMenuW(m, MF_SEPARATOR, 0, nullptr); oge(m, M_BASLAT, L"Windows ile başlat", baslatAcik()); oge(m, M_KAPAT, L"Kapat", false);
  // Menü saatin yanına açılsın; soldayken sağa açılan alt menüler de saati kapatmasın diye arada yer kalır
  RECT r; GetWindowRect(pencere, &r); MONITORINFO mi = {sizeof(mi)}; GetMonitorInfoW(MonitorFromWindow(pencere, MONITOR_DEFAULTTONEAREST), &mi);
  bool sol = (r.left + r.right) / 2 > (mi.rcWork.left + mi.rcWork.right) / 2;
  menuOrta = {(r.left + r.right) / 2, (r.top + r.bottom) / 2}; menude = true;
  SetForegroundWindow(pencere);
  int id = 0;
  for (int d = 0; d < 2; d++) { // saat yeni öne geçtiyse odak değişimi menüyü hemen kapatabilir: bir kez daha aç
    DWORD t = GetTickCount();
    id = (int)TrackPopupMenuEx(m, TPM_RETURNCMD | TPM_RIGHTBUTTON | (sol ? TPM_RIGHTALIGN : TPM_LEFTALIGN), sol ? r.left - MulDiv(170, dpi(), 96) : r.right + 6, max(p.y - 40, r.top), pencere, nullptr);
    if (id || GetTickCount() - t > 250) break;
  }
  PostMessageW(pencere, WM_NULL, 0, 0); DestroyMenu(m);
  bool vardi = onizle; onizle = false;
  if (id == M_KAPAT) { menude = false; guncelle(); DestroyWindow(pencere); return; }
  if (id == M_BASLAT) { if (vardi) guncelle(true); baslatDegistir(); }
  else if (id && sec(ayar, id)) { guncelle(true); if (id == M_USTTE) ustte(); ayarYaz(); }
  else if (vardi) guncelle(true);
  menude = false; kur();
}

static LRESULT CALLBACK olay(HWND h, UINT m, WPARAM w, LPARAM l) {
  switch (m) {
    case WM_TIMER: guncelle(); kur(); return 0;
    case WM_LBUTTONDOWN: ReleaseCapture(); SendMessageW(h, WM_NCLBUTTONDOWN, HTCAPTION, 0); return 0;
    case WM_EXITSIZEMOVE: ayarYaz(); return 0;
    case WM_RBUTTONDOWN: SetForegroundWindow(h); return 0; // menüden önce öne geç; yoksa odak değişimi menüyü kapatabilir
    case WM_RBUTTONUP: PostMessageW(h, WM_MENU, 0, 0); return 0;
    case WM_MENU: { POINT p; GetCursorPos(&p); menuAc(p); return 0; }
    case WM_CONTEXTMENU: { POINT p = {GET_X_LPARAM(l), GET_Y_LPARAM(l)}; if (l == -1) { RECT r; GetWindowRect(h, &r); p = {r.left + 60, r.top + 60}; } menuAc(p); return 0; }
    case WM_NCRBUTTONUP: { POINT p; GetCursorPos(&p); menuAc(p); return 0; }
    case WM_MENUSELECT: { // üzerine gelinen seçeneği saatte canlı göster
      onizleme = ayar; bool yeni = !(HIWORD(w) & (MF_POPUP | MF_SEPARATOR)) && HIWORD(w) != 0xFFFF && sec(onizleme, LOWORD(w));
      if (yeni || onizle) { onizle = yeni; guncelle(true); kur(); } return 0; }
    case WM_MOUSEWHEEL: { int yon = GET_WHEEL_DELTA_WPARAM(w) > 0 ? 1 : -1; // teker: boyut, Ctrl+teker: opaklık
      if (GET_KEYSTATE_WPARAM(w) & MK_CONTROL) ayar.opak = max(20, min(100, ayar.opak + yon * 5)); else ayar.boyut = max(120, min(800, ayar.boyut + yon * 20));
      guncelle(true); ayarYaz(); return 0; }
    case WM_DPICHANGED: { RECT* o = (RECT*)l; SetWindowPos(h, nullptr, o->left, o->top, o->right - o->left, o->bottom - o->top, SWP_NOZORDER | SWP_NOACTIVATE); guncelle(); return 0; }
    case WM_DISPLAYCHANGE: ekranaAl(); guncelle(); return 0;
    case WM_TIMECHANGE: guncelle(); kur(); return 0;
    case WM_ENDSESSION: if (w) ayarYaz(); return 0;
    case WM_CLOSE: DestroyWindow(h); return 0;
    case WM_DESTROY: ayarYaz(); CloseHandle(tekKopya); PostQuitMessage(0); return 0;
  }
  return DefWindowProcW(h, m, w, l);
}

int WINAPI WinMain(HINSTANCE ornek, HINSTANCE, LPSTR, int) {
  tekKopya = CreateMutexW(nullptr, FALSE, L"Saat24_Widget_exe"); if (GetLastError() == ERROR_ALREADY_EXISTS) return 0;
  // Her ekranın kendi ölçeğinde keskin çizim (Windows 10 1703+); eski sistemde ana ekran ölçeği
  typedef BOOL (WINAPI *DpiKur)(HANDLE); DpiKur dk = (DpiKur)(void*)GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetProcessDpiAwarenessContext");
  if (!dk || !dk((HANDLE)(INT_PTR)-4)) SetProcessDPIAware();
  GdiplusStartupInput gi; ULONG_PTR jeton; GdiplusStartup(&jeton, &gi, nullptr);
  ayarOku();
  if (!baslatKaydi().empty()) baslatYaz(); // exe taşındıysa başlangıç kaydı yeni yeri göstersin
  WNDCLASSEXW s = {sizeof(s)}; s.lpfnWndProc = olay; s.hInstance = ornek; s.hCursor = LoadCursorW(nullptr, (LPCWSTR)IDC_ARROW); s.hIcon = LoadIconW(ornek, MAKEINTRESOURCEW(1)); s.lpszClassName = L"Saat24";
  RegisterClassExW(&s);
  // WS_EX_TOOLWINDOW: Alt+Tab'da ve görev çubuğunda görünmez
  pencere = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOOLWINDOW, L"Saat24", L"Saat24", WS_POPUP, 0, 0, 10, 10, nullptr, nullptr, ornek, nullptr);
  RECT is; SystemParametersInfoW(SPI_GETWORKAREA, 0, &is, 0);
  bool var = GetPrivateProfileIntW(L"Saat", L"yer", 0, dosya.c_str());
  int x = (int)GetPrivateProfileIntW(L"Saat", L"x", 0, dosya.c_str()), y = (int)GetPrivateProfileIntW(L"Saat", L"y", 0, dosya.c_str());
  if (var) SetWindowPos(pencere, nullptr, x, y, 10, 10, SWP_NOZORDER | SWP_NOACTIVATE); // önce doğru ekrana, ölçeği öğrenmek için
  int b = MulDiv(ayar.boyut, dpi(), 96); if (!var) { x = is.right - b - 24; y = is.top + 24; }
  SetWindowPos(pencere, nullptr, x, y, b, b, SWP_NOZORDER | SWP_NOACTIVATE);
  ekranaAl(); guncelle(); ShowWindow(pencere, SW_SHOWNOACTIVATE); ustte();
  kur();
  MSG m; while (GetMessageW(&m, nullptr, 0, 0) > 0) { TranslateMessage(&m); DispatchMessageW(&m); }
  GdiplusShutdown(jeton);
  return 0;
}
