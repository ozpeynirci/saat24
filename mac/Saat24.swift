// Saat24 (macOS): 24 saat gösteren, iki kollu analog masaüstü saati.
// Windows sürümünün (Saat24.cpp) karşılığı. Derlemek için: ./derle.sh
import AppKit
import ServiceManagement

// ---------- Seçenekler ----------
struct Renk { let ad: String; let kadran, yazi, soluk, vurgu, gunduz, gece, akrep: UInt32
  init(_ ad: String, _ k: UInt32, _ y: UInt32, _ s: UInt32, _ v: UInt32, _ gu: UInt32, _ ge: UInt32, _ a: UInt32) {
    self.ad = ad; kadran = k; yazi = y; soluk = s; vurgu = v; gunduz = gu; gece = ge; akrep = a }
}
let RENKLER = [
  Renk("Kehribar",   0x2a2624, 0xf4f1ec, 0x98928c, 0xf0a00c, 0x6c6b67, 0x151211, 0xf0a00c),
  Renk("Neon yeşil", 0x2a2624, 0xf4f1ec, 0x98928c, 0x3fe022, 0x6c6b67, 0x151211, 0x3fe022),
  Renk("Güneş",      0x2c2624, 0xfbf3e6, 0xa3968c, 0xf0a020, 0xee9d1c, 0x15110f, 0xf6dfb8),
  Renk("Mavi",       0x1c2126, 0xf1f5f8, 0x8b99a6, 0xf0a020, 0x2c72b3, 0x0f1215, 0xf0a020),
  Renk("Kar",        0xf5f5f3, 0x26282a, 0x7c8082, 0xcf2f2b, 0xffffff, 0xc2c5c4, 0xcf2f2b),
  Renk("Zeytin",     0xf3ece0, 0x1d1f17, 0x77755f, 0x56652a, 0xfffaf1, 0x9aa673, 0x56652a),
  Renk("Gece",       0x1f2325, 0xf1efe9, 0x8d9494, 0xff7a4d, 0x4a7088, 0x0f1316, 0xff7a4d),
  Renk("Taş",        0xf3f1eb, 0x24282a, 0x77766f, 0xc63d17, 0xbfdce8, 0x46525e, 0xc63d17),
  Renk("Orman",      0x1d3f32, 0xf3f0e2, 0x93ad9d, 0xf3c64b, 0x5b8f70, 0x0f261d, 0xf3c64b),
  Renk("Kil",        0xa94a2b, 0xfff4ea, 0xe9b59d, 0xffd98a, 0xd98256, 0x5f2414, 0xffd98a),
  Renk("Turuncu",    0xea5b0c, 0xffffff, 0xffc5a1, 0x1f1a17, 0xff9a4d, 0x872e05, 0x1f1a17),
]
let SEHIRLER: [(ad: String, en: Double, boy: Double)] = [
  ("Adana", 37.00, 35.32), ("Ankara", 39.93, 32.86), ("Antalya", 36.89, 30.70), ("Bursa", 40.19, 29.06),
  ("Çanakkale", 40.15, 26.41), ("Diyarbakır", 37.91, 40.24), ("Erzurum", 39.90, 41.27), ("İstanbul", 41.01, 28.98),
  ("İzmir", 38.42, 27.14), ("Konya", 37.87, 32.48), ("Trabzon", 41.00, 39.72), ("Van", 38.49, 43.38),
]
let CIZGILER = ["Yok", "6-18", "Yerel saat"], SANIYELER = ["Yok", "Sekmeli", "Akıcı"]
let BOYUTLAR = [160, 200, 240, 280, 340, 400, 460, 520], OPAKLAR = [100, 90, 80, 70, 60, 50, 40, 30]

struct Ayar: Equatable {
  var renk = 0, cizgi = 2, sehir = 8, boyut = 280, opak = 100, nokta = 0
  var ustte = false, hepsi = false, oniki = false

  static func oku() -> Ayar {
    let d = UserDefaults.standard; var a = Ayar()
    func s(_ ad: String, _ v: Int, _ aralik: ClosedRange<Int>) -> Int {
      guard d.object(forKey: ad) != nil else { return v }
      let n = d.integer(forKey: ad); return aralik.contains(n) ? n : v
    }
    a.renk = s("renk", 0, 0...RENKLER.count - 1); a.cizgi = s("cizgi", 2, 0...2); a.sehir = s("sehir", 8, 0...SEHIRLER.count - 1)
    a.boyut = s("boyut", 280, 120...800); a.opak = s("opak", 100, 20...100); a.nokta = s("nokta", 0, 0...2)
    a.ustte = d.bool(forKey: "ustte"); a.hepsi = d.bool(forKey: "hepsi"); a.oniki = d.bool(forKey: "oniki")
    return a
  }
  func yaz() {
    let d = UserDefaults.standard
    d.set(renk, forKey: "renk"); d.set(cizgi, forKey: "cizgi"); d.set(sehir, forKey: "sehir"); d.set(boyut, forKey: "boyut"); d.set(opak, forKey: "opak")
    d.set(nokta, forKey: "nokta"); d.set(ustte, forKey: "ustte"); d.set(hepsi, forKey: "hepsi"); d.set(oniki, forKey: "oniki")
  }
}

// ---------- Zaman ve güneş (NOAA yaklaşık denklemi) ----------
struct An { let yil, ay, gun, saniye: Int; let kesir: Double // saniye: günün kaçıncı saniyesi, kesir: 0-1
  init(_ t: Date = Date()) {
    let c = Calendar(identifier: .gregorian).dateComponents([.year, .month, .day, .hour, .minute, .second], from: t)
    yil = c.year!; ay = c.month!; gun = c.day!; saniye = c.hour! * 3600 + c.minute! * 60 + c.second!
    let s = t.timeIntervalSince1970; kesir = s - s.rounded(.down)
  }
  var gunNo: Int { yil * 400 + ay * 32 + gun }
}
func gunes(_ n: An, en: Double, boy: Double) -> (dogus: Double, batis: Double) {
  var utc = Calendar(identifier: .gregorian); utc.timeZone = TimeZone(identifier: "UTC")!
  let gece = utc.date(from: DateComponents(year: n.yil, month: n.ay, day: n.gun))!
  let sira = Double(utc.ordinality(of: .day, in: .year, for: gece)! - 1)
  let g = 2 * Double.pi / 365 * sira, r = Double.pi / 180
  let z1 = 0.000075 + 0.001868 * cos(g) - 0.032077 * sin(g)
  let zd = 229.18 * (z1 - 0.014615 * cos(2 * g) - 0.040849 * sin(2 * g))
  let e1 = 0.006918 - 0.399912 * cos(g) + 0.070257 * sin(g)
  let e2 = -0.006758 * cos(2 * g) + 0.000907 * sin(2 * g) - 0.002697 * cos(3 * g) + 0.00148 * sin(3 * g)
  let e = e1 + e2
  let y = acos(cos(90.833 * r) / (cos(en * r) * cos(e)) - tan(en * r) * tan(e)) / r
  func yerel(_ dk: Double) -> Double { Double(An(gece.addingTimeInterval(dk * 60)).saniye) / 60 }
  return (yerel(720 - 4 * (boy + y) - zd), yerel(720 - 4 * (boy - y) - zd))
}

// ---------- Çizim (400x400 tuval, sol üst köşe 0,0) ----------
func cg(_ c: UInt32, _ a: CGFloat = 1) -> CGColor {
  CGColor(srgbRed: CGFloat((c >> 16) & 255) / 255, green: CGFloat((c >> 8) & 255) / 255, blue: CGFloat(c & 255) / 255, alpha: a)
}
func yer(_ aci: Double, _ u: Double) -> CGPoint { let t = aci * .pi / 180; return CGPoint(x: 200 + u * sin(t), y: 200 - u * cos(t)) }
func daire(_ g: CGContext, _ m: CGPoint, _ r: Double, _ c: CGColor) {
  g.setFillColor(c); g.fillEllipse(in: CGRect(x: m.x - r, y: m.y - r, width: 2 * r, height: 2 * r))
}
let ORTA = CGPoint(x: 200, y: 200)

func rakam(_ g: CGContext, _ s: String, _ p: CGPoint, _ boy: CGFloat, _ c: CGColor) { // yazıyı çizgi olarak al: gerçek ortasından yerleşir
  let satir = CTLineCreateWithAttributedString(NSAttributedString(string: s, attributes: [.font: NSFont.systemFont(ofSize: boy, weight: .light)]))
  let yol = CGMutablePath()
  for parca in CTLineGetGlyphRuns(satir) as! [CTRun] {
    let font = (CTRunGetAttributes(parca) as NSDictionary)[kCTFontAttributeName as String] as! CTFont
    for i in 0..<CTRunGetGlyphCount(parca) {
      var h = CGGlyph(), o = CGPoint.zero
      CTRunGetGlyphs(parca, CFRange(location: i, length: 1), &h); CTRunGetPositions(parca, CFRange(location: i, length: 1), &o)
      if let y = CTFontCreatePathForGlyph(font, h, nil) { yol.addPath(y, transform: CGAffineTransform(translationX: o.x, y: o.y)) }
    }
  }
  let k = yol.boundingBoxOfPath
  g.saveGState(); g.translateBy(x: p.x, y: p.y); g.scaleBy(x: 1, y: -1); g.translateBy(x: -k.midX, y: -k.midY)
  g.addPath(yol); g.setFillColor(c); g.fillPath(); g.restoreGState()
}
func kadranCiz(_ g: CGContext, _ a: Ayar, _ n: An) {
  let c = RENKLER[a.renk], kay = a.oniki ? 180.0 : 0
  daire(g, ORTA, 199, cg(c.kadran))
  g.setLineCap(.butt); g.setLineWidth(4); g.setStrokeColor(cg(c.soluk, 0.3)); g.strokeEllipse(in: CGRect(x: 10, y: 10, width: 380, height: 380))
  if a.cizgi > 0 {
    var d = 360.0, b = 1080.0
    if a.cizgi == 2 { let s = SEHIRLER[a.sehir]; (d, b) = gunes(n, en: s.en, boy: s.boy) }
    if b < d { b += 1440 } // başka saat diliminde batım gece yarısını aşabilir
    daire(g, ORTA, 109, cg(c.gece))
    let bas = (d / 4 + kay - 90) * .pi / 180, son = bas + (b - d) / 4 * .pi / 180
    g.beginPath(); g.addArc(center: ORTA, radius: 109, startAngle: bas, endAngle: son, clockwise: false); g.closePath()
    g.setFillColor(cg(c.gunduz)); g.fillPath()
  }
  func cizgi(_ aci: Double, _ i: Double, _ d: Double, _ w: CGFloat, _ r: UInt32) {
    g.setLineWidth(w); g.setStrokeColor(cg(r)); g.strokeLineSegments(between: [yer(aci, i), yer(aci, d)])
  }
  for i in 0..<60 { i % 5 != 0 ? cizgi(Double(i) * 6, 173.5, 178, 1.3, c.soluk) : cizgi(Double(i) * 6, 169, 178, 2.4, c.yazi) }
  for i in 0..<96 { i % 4 != 0 ? cizgi(Double(i) * 3.75, 116, 121, 1.1, c.soluk) : cizgi(Double(i) * 3.75, 112, 121, 2, c.yazi) }
  for h in 0..<24 where a.hepsi || h % 2 == 0 { rakam(g, String(h == 0 ? 24 : h), yer(Double(h) * 15 + kay, 145), a.hepsi ? 18 : 23, cg(c.yazi)) }
}
// Ucuna doğru incelen, uçları yuvarlak kol. ka, kb: kuyruktaki ve uçtaki yarıçap
func kol(_ g: CGContext, _ aci: Double, _ kuyruk: Double, _ uc: Double, _ ka: Double, _ kb: Double, _ c: UInt32) {
  let t = acos((ka - kb) / (kuyruk + uc)), p = CGMutablePath()
  p.addArc(center: CGPoint(x: uc, y: 0), radius: kb, startAngle: t, endAngle: -t, clockwise: true)
  p.addArc(center: CGPoint(x: -kuyruk, y: 0), radius: ka, startAngle: -t, endAngle: t, clockwise: true)
  p.closeSubpath()
  g.saveGState(); g.translateBy(x: 200, y: 200); g.rotate(by: (aci - 90) * .pi / 180)
  g.addPath(p); g.setFillColor(cg(c)); g.fillPath(); g.restoreGState()
}
func kollarCiz(_ g: CGContext, _ a: Ayar, _ n: An) {
  let c = RENKLER[a.renk], kay = a.oniki ? 180.0 : 0, sa = Double(n.saniye) / 240, dk = Double(n.saniye % 3600) / 10
  let bas = (kay - 90) * .pi / 180
  g.beginPath(); g.addArc(center: ORTA, radius: 190, startAngle: bas, endAngle: bas + max(sa, 0.01) * .pi / 180, clockwise: false)
  g.setLineCap(.round); g.setLineWidth(4); g.setStrokeColor(cg(c.vurgu)); g.strokePath()
  kol(g, sa + kay, 24, 105, 5, 4.2, c.kadran); kol(g, sa + kay, 24, 105, 3.7, 2.9, c.akrep)
  kol(g, dk, 34, 165, 3.7, 2.7, c.kadran); kol(g, dk, 34, 165, 2.5, 1.5, c.yazi)
  daire(g, ORTA, 7.5, cg(c.yazi)); daire(g, ORTA, 2.8, cg(c.kadran))
}
// Sekmeli saniye: yeni çizgiye atlar, hafifçe taşıp yerine oturur
func sekme(_ s: Double) -> Double { let t = s / 0.26; return t >= 1 ? 1 : 1 - exp(-7 * t) * cos(13 * t) * (1 - t) }

// ---------- Görünüm: kadran, kollar ve saniye noktası ayrı katmanlar ----------
final class Katman: CALayer {
  var ciz: ((CGContext) -> Void)?
  var tuval: CGFloat = 400 // katmanın kapladığı tuval birimi
  override func draw(in g: CGContext) {
    let o = bounds.width / tuval
    g.translateBy(x: 0, y: bounds.height); g.scaleBy(x: o, y: -o); ciz?(g)
  }
  override func action(forKey event: String) -> CAAction? { nil } // kendiliğinden geçiş yapma
}
final class Gorunum: NSView {
  let kadran = Katman(), kollar = Katman(), nokta = Katman()
  private var son: (a: Ayar, gun: Int, saniye: Int, olcek: CGFloat)?
  weak var saat: Saat?

  override init(frame: NSRect) {
    super.init(frame: frame); wantsLayer = true
    nokta.tuval = 12
    for k in [kadran, kollar, nokta] { layer!.addSublayer(k) }
  }
  required init?(coder: NSCoder) { fatalError() }

  func guncelle(_ a: Ayar) {
    let n = An(), b = bounds.width, o = b / 400, olcek = window?.backingScaleFactor ?? 2, c = RENKLER[a.renk]
    let yeni = son == nil || son!.a != a || son!.gun != n.gunNo || son!.olcek != olcek || kadran.bounds.width != b
    if yeni {
      for k in [kadran, kollar] { k.frame = bounds; k.contentsScale = olcek }
      nokta.bounds = CGRect(x: 0, y: 0, width: 12 * o, height: 12 * o); nokta.contentsScale = olcek; nokta.isHidden = a.nokta == 0
      kadran.ciz = { kadranCiz($0, a, n) }; kadran.setNeedsDisplay()
      nokta.ciz = { let m = CGPoint(x: 6, y: 6); daire($0, m, 5, cg(c.kadran)); daire($0, m, 3.8, cg(c.vurgu)) }; nokta.setNeedsDisplay()
    }
    if yeni || son!.saniye != n.saniye { kollar.ciz = { kollarCiz($0, a, n) }; kollar.setNeedsDisplay() }
    if a.nokta > 0 {
      let s = Double(n.saniye % 60), p = yer((a.nokta == 2 ? s + n.kesir : s - 1 + sekme(n.kesir)) * 6, 174)
      nokta.position = CGPoint(x: p.x * o, y: (400 - p.y) * o)
    }
    son = (a, n.gunNo, n.saniye, olcek)
  }
  override func hitTest(_ p: NSPoint) -> NSView? { hypot(p.x - frame.midX, p.y - frame.midY) <= frame.width / 2 ? self : nil }
  override func acceptsFirstMouse(for event: NSEvent?) -> Bool { true }
  override func mouseDown(with e: NSEvent) { e.modifierFlags.contains(.control) ? saat?.menuAc() : window?.performDrag(with: e) }
  override func rightMouseDown(with e: NSEvent) { saat?.menuAc() }
  override func scrollWheel(with e: NSEvent) { saat?.teker(e) }
  override func viewDidChangeBackingProperties() { saat?.guncelle() }
}

// ---------- Uygulama ----------
final class Saat: NSObject, NSApplicationDelegate, NSMenuDelegate, NSWindowDelegate {
  var ayar = Ayar.oku(), onizleme: Ayar?   // onizleme: menüde üzerine gelinen seçenek
  var pencere: NSPanel!, gorunum: Gorunum!, zaman: Timer?
  var menuOrta: NSPoint?                    // menü açılırken saatin ortası: önizlemeler hep buna göre yerleşir
  var secimler: [Int: (inout Ayar) -> Void] = [:], tekerBirikim = 0.0
  var su: Ayar { onizleme ?? ayar }

  func applicationDidFinishLaunching(_ n: Notification) {
    let b = CGFloat(ayar.boyut)
    pencere = NSPanel(contentRect: NSRect(x: 0, y: 0, width: b, height: b), styleMask: [.borderless, .nonactivatingPanel], backing: .buffered, defer: false)
    pencere.isOpaque = false; pencere.backgroundColor = .clear; pencere.hasShadow = false
    pencere.hidesOnDeactivate = false; pencere.isReleasedWhenClosed = false; pencere.title = "Saat24"
    pencere.collectionBehavior = [.canJoinAllSpaces, .stationary, .ignoresCycle]
    gorunum = Gorunum(frame: NSRect(x: 0, y: 0, width: b, height: b)); gorunum.autoresizingMask = [.width, .height]; gorunum.saat = self
    pencere.contentView = gorunum
    let d = UserDefaults.standard
    if d.object(forKey: "x") != nil { pencere.setFrameOrigin(NSPoint(x: d.double(forKey: "x"), y: d.double(forKey: "y"))) } else { koseye() }
    ekranaAl(); ustte(); pencere.delegate = self; pencere.orderFrontRegardless(); guncelle(); kur()
    NotificationCenter.default.addObserver(self, selector: #selector(ekranDegisti), name: NSApplication.didChangeScreenParametersNotification, object: nil)
    NSWorkspace.shared.notificationCenter.addObserver(self, selector: #selector(uyandi), name: NSWorkspace.didWakeNotification, object: nil)
  }
  @objc func ekranDegisti() { ekranaAl(); guncelle() }
  @objc func uyandi() { guncelle(); kur() }
  func koseye() {
    guard let e = NSScreen.main?.visibleFrame else { return }
    pencere.setFrameOrigin(NSPoint(x: e.maxX - pencere.frame.width - 24, y: e.maxY - pencere.frame.height - 24))
  }
  func ekranaAl() { // saat tamamen ekran dışında kaldıysa köşeye al
    let o = NSPoint(x: pencere.frame.midX, y: pencere.frame.midY)
    if !NSScreen.screens.contains(where: { $0.frame.contains(o) }) { koseye() }
  }
  func ustte() { pencere.level = ayar.ustte ? .floating : .normal }
  func windowDidMove(_ n: Notification) { if menuOrta == nil { yerYaz() } }
  func yerYaz() { let d = UserDefaults.standard; d.set(Double(pencere.frame.minX), forKey: "x"); d.set(Double(pencere.frame.minY), forKey: "y") }

  func guncelle() {
    guard pencere != nil else { return }
    let a = su, b = CGFloat(a.boyut), f = pencere.frame
    if f.width != b || menuOrta != nil {
      let o = menuOrta ?? NSPoint(x: f.midX, y: f.midY); var k = NSPoint(x: o.x - b / 2, y: o.y - b / 2)
      if f.width != b, let e = (NSScreen.screens.first { $0.frame.contains(o) } ?? NSScreen.main)?.visibleFrame { // büyürken ekranın dışına taşma
        k.x = max(e.minX, min(k.x, e.maxX - b)); k.y = max(e.minY, min(k.y, e.maxY - b))
      }
      if f.width != b { pencere.setFrame(NSRect(x: k.x, y: k.y, width: b, height: b), display: true) }
    }
    pencere.alphaValue = CGFloat(a.opak) / 100
    gorunum.guncelle(a)
  }
  // Sonraki kare: akışta saniyede 30, sekmede yalnız atlama anında sık, yoksa saniye başında
  func kur() {
    zaman?.invalidate()
    let k = An().kesir, ara = su.nokta == 2 ? 1.0 / 30 : su.nokta == 1 && k < 0.27 ? 1.0 / 60 : 1.002 - k
    let t = Timer(timeInterval: ara, repeats: false) { [weak self] _ in self?.guncelle(); self?.kur() }
    RunLoop.main.add(t, forMode: .common); zaman = t // .common: menü açıkken de işlesin
  }
  func teker(_ e: NSEvent) { // boyut; Option ile opaklık
    guard e.momentumPhase == [] else { return }
    let yon = e.isDirectionInvertedFromDevice ? -1.0 : 1.0
    tekerBirikim += Double(e.scrollingDeltaY) * yon / (e.hasPreciseScrollingDeltas ? 12 : 1)
    let adim = Int(tekerBirikim); guard adim != 0 else { return }
    tekerBirikim -= Double(adim); let k = max(-3, min(3, adim))
    if e.modifierFlags.contains(.option) { ayar.opak = max(20, min(100, ayar.opak + k * 5)) } else { ayar.boyut = max(120, min(800, ayar.boyut + k * 10)) }
    guncelle(); ayar.yaz(); yerYaz()
  }

  // ---------- Sağ tık menüsü ----------
  func menuAc() {
    let m = NSMenu(); m.delegate = self; m.autoenablesItems = false; secimler = [:]; var no = 0
    func oge(_ x: NSMenu, _ ad: String, _ secili: Bool, _ is_: @escaping (inout Ayar) -> Void) {
      let i = NSMenuItem(title: ad, action: #selector(secildi(_:)), keyEquivalent: ""); i.target = self; i.state = secili ? .on : .off
      no += 1; i.tag = no; secimler[no] = is_; x.addItem(i)
    }
    func alt(_ ad: String, _ adlar: [String], _ secili: Int?, _ is_: @escaping (inout Ayar, Int) -> Void) {
      let x = NSMenu(); x.delegate = self; x.autoenablesItems = false
      for (k, a) in adlar.enumerated() { oge(x, a, k == secili) { is_(&$0, k) } }
      let i = NSMenuItem(title: ad, action: nil, keyEquivalent: ""); i.submenu = x; m.addItem(i)
    }
    alt("Renk", RENKLER.map(\.ad), ayar.renk) { $0.renk = $1 }
    alt("Gündüz-gece çizgisi", CIZGILER, ayar.cizgi) { $0.cizgi = $1 }
    alt("Saniye", SANIYELER, ayar.nokta) { $0.nokta = $1 }
    alt("Şehir", SEHIRLER.map(\.ad), ayar.sehir) { $0.sehir = $1; $0.cizgi = 2 }
    alt("Boyut", BOYUTLAR.map { "\($0) px" }, BOYUTLAR.firstIndex(of: ayar.boyut)) { $0.boyut = BOYUTLAR[$1] }
    alt("Opaklık", OPAKLAR.map { "%\($0)" }, OPAKLAR.firstIndex(of: ayar.opak)) { $0.opak = OPAKLAR[$1] }
    m.addItem(.separator())
    oge(m, "Her zaman üstte", ayar.ustte) { $0.ustte.toggle() }
    oge(m, "Bütün rakamlar", ayar.hepsi) { $0.hepsi.toggle() }
    oge(m, "12 üstte, 24 altta", ayar.oniki) { $0.oniki.toggle() }
    m.addItem(.separator())
    let g = NSMenuItem(title: "Mac açılınca başlat", action: #selector(baslatDegistir), keyEquivalent: ""); g.target = self
    g.state = SMAppService.mainApp.status == .enabled ? .on : .off; m.addItem(g)
    let k = NSMenuItem(title: "Kapat", action: #selector(kapat), keyEquivalent: ""); k.target = self; m.addItem(k)
    // Menü saatin yanına açılsın; soldayken sağa açılan alt menüler de saati kapatmasın diye arada yer kalır
    let f = pencere.frame, e = (pencere.screen ?? NSScreen.main)?.visibleFrame ?? f
    let altEn = m.items.compactMap { $0.submenu?.size.width }.max() ?? 0
    let x = f.midX > e.midX ? max(e.minX, f.minX - m.size.width - altEn - 6) : f.maxX + 6
    menuOrta = NSPoint(x: f.midX, y: f.midY)
    m.popUp(positioning: nil, at: NSPoint(x: x, y: min(f.maxY, e.maxY)), in: nil)
    // Seçimin eylemi popUp dönmeden çalışır; burada yalnız önizleme kapanır
    onizleme = nil; guncelle(); menuOrta = nil; yerYaz(); kur()
  }
  func menu(_ menu: NSMenu, willHighlight i: NSMenuItem?) { // üzerine gelinen seçeneği saatte canlı göster
    var a = ayar; if let i = i, let s = secimler[i.tag] { s(&a); onizleme = a } else { onizleme = nil }
    guncelle(); kur()
  }
  @objc func secildi(_ i: NSMenuItem) { secimler[i.tag]?(&ayar); onizleme = nil; ayar.yaz(); ustte(); guncelle(); if menuOrta == nil { yerYaz() }; kur() }
  @objc func kapat() { NSApp.terminate(nil) }
  func uyar(_ baslik: String, _ metin: String) { NSApp.activate(ignoringOtherApps: true); let u = NSAlert(); u.messageText = baslik; u.informativeText = metin; u.runModal() }
  @objc func baslatDegistir() {
    let s = SMAppService.mainApp
    if s.status != .enabled && Bundle.main.bundlePath.contains("/AppTranslocation/") { // indirilen yerden açılınca macOS geçici bir kopya çalıştırır
      return uyar("Önce Saat24'ü taşıyın", "Saat24'ü kapatıp Uygulamalar klasörüne sürükleyin, oradan açıp yeniden deneyin.")
    }
    do { if s.status == .enabled { try s.unregister() } else { try s.register() } }
    catch { return uyar("Başlangıç ayarı değiştirilemedi", error.localizedDescription) }
    if s.status == .requiresApproval { SMAppService.openSystemSettingsLoginItems() }
  }
}

// derle.sh simgeyi de bu çizimden üretir: Saat24 --simge dosya.png
if CommandLine.arguments.count == 3, CommandLine.arguments[1] == "--simge" {
  let b = 1024, g = CGContext(data: nil, width: b, height: b, bitsPerComponent: 8, bytesPerRow: 0, space: CGColorSpace(name: CGColorSpace.sRGB)!, bitmapInfo: CGImageAlphaInfo.premultipliedLast.rawValue)!
  let o = 860.0 / 400; g.translateBy(x: 82, y: 942); g.scaleBy(x: o, y: -o)
  let t = Calendar(identifier: .gregorian).date(from: DateComponents(year: 2026, month: 3, day: 21, hour: 10, minute: 8))!
  var a = Ayar(); a.cizgi = 1; kadranCiz(g, a, An(t)); kollarCiz(g, a, An(t))
  try! NSBitmapImageRep(cgImage: g.makeImage()!).representation(using: .png, properties: [:])!.write(to: URL(fileURLWithPath: CommandLine.arguments[2]))
  exit(0)
}
let uygulama = NSApplication.shared, saat = Saat()
uygulama.delegate = saat; uygulama.setActivationPolicy(.accessory) // Dock'ta ve Cmd+Tab'da görünmez
uygulama.run()
