#!/bin/bash
# Saat24.app ve Saat24-mac.zip üretir. Gerekli: Xcode komut satırı araçları (xcode-select --install)
set -euo pipefail
cd "$(dirname "$0")"
T=$(mktemp -d); trap 'rm -rf "$T"' EXIT
for m in arm64 x86_64; do swiftc -O -swift-version 5 -target $m-apple-macos13.0 Saat24.swift -o "$T/$m"; done
A="$T/Saat24.app"; mkdir -p "$A/Contents/MacOS" "$A/Contents/Resources" "$T/s.iconset"
lipo -create "$T/arm64" "$T/x86_64" -output "$A/Contents/MacOS/Saat24"; strip -x "$A/Contents/MacOS/Saat24"
"$A/Contents/MacOS/Saat24" --simge "$T/s.png"
for b in 16 32 128 256 512; do
  sips -z $b $b "$T/s.png" --out "$T/s.iconset/icon_${b}x$b.png" >/dev/null
  sips -z $((b * 2)) $((b * 2)) "$T/s.png" --out "$T/s.iconset/icon_${b}x$b@2x.png" >/dev/null
done
iconutil -c icns "$T/s.iconset" -o "$A/Contents/Resources/Saat24.icns"
cat > "$A/Contents/Info.plist" <<'P'
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0"><dict>
<key>CFBundleIdentifier</key><string>io.github.ozpeynirci.saat24</string>
<key>CFBundleName</key><string>Saat24</string>
<key>CFBundleExecutable</key><string>Saat24</string>
<key>CFBundleIconFile</key><string>Saat24</string>
<key>CFBundlePackageType</key><string>APPL</string>
<key>CFBundleShortVersionString</key><string>1.0</string>
<key>CFBundleVersion</key><string>1</string>
<key>CFBundleDevelopmentRegion</key><string>tr</string>
<key>LSMinimumSystemVersion</key><string>13.0</string>
<key>LSUIElement</key><true/>
<key>NSHighResolutionCapable</key><true/>
</dict></plist>
P
codesign --force --sign - "$A"
rm -rf Saat24.app; mv "$A" .
ditto -c -k --keepParent Saat24.app ../Saat24-mac.zip
echo "Hazır: Saat24.app ve Saat24-mac.zip"
