# embed_web.py - Web dosyalarını firmware/include/web_assets.h içine gömer (Görev 2 sahibi)
# Bu betik PlatformIO pre-build adımı olarak otomatik çalışır.
from pathlib import Path

try:
    Import("env")  # PlatformIO SCons ortamı
    PROJECT_DIR = Path(env["PROJECT_DIR"])
except NameError:
    # Doğrudan terminalden çalıştırılırsa (python firmware/scripts/embed_web.py)
    PROJECT_DIR = Path(__file__).resolve().parents[1]

REPO_ROOT = PROJECT_DIR.parent
WEB_DIR = REPO_ROOT / "web"
OUT_HEADER = PROJECT_DIR / "include" / "web_assets.h"

# FONKSIYON_SOZLESMESI.md sembol adları
ASSETS = [
    ("index.html", "WEB_INDEX"),
    ("style.css", "WEB_STYLE"),
    ("model.js", "WEB_MODEL"),
    ("ui.js", "WEB_UI"),
    ("app.js", "WEB_APP"),
]


def format_byte_array(data: bytes, bytes_per_line: int = 16) -> str:
    if not data:
        return "  0x00"
    lines = []
    for i in range(0, len(data), bytes_per_line):
        chunk = data[i : i + bytes_per_line]
        hex_vals = ", ".join(f"0x{b:02X}" for b in chunk)
        lines.append(f"  {hex_vals}")
    return ",\n".join(lines)


def generate_header() -> None:
    OUT_HEADER.parent.mkdir(parents=True, exist_ok=True)

    parts = [
        "// OTOMATİK ÜRETİLMİŞTİR - ELLE DÜZENLEMEYİN (firmware/scripts/embed_web.py)",
        "#pragma once",
        "",
        "#include <Arduino.h>",
        "#include <stddef.h>",
        "#include <stdint.h>",
        "",
    ]

    for filename, symbol in ASSETS:
        src_path = WEB_DIR / filename
        if not src_path.exists():
            raise FileNotFoundError(f"Gömülecek web dosyası bulunamadı: {src_path}")

        raw = src_path.read_bytes()
        parts.append(f"// Kaynak: web/{filename} ({len(raw)} bayt)")
        parts.append(f"const uint8_t {symbol}[] PROGMEM = {{")
        parts.append(format_byte_array(raw))
        parts.append("};")
        parts.append(f"constexpr size_t {symbol}_LEN = {len(raw)};")
        parts.append("")

    content = "\n".join(parts) + "\n"

    # Yalnız içerik değiştiyse dosyaya yaz (gereksiz yeniden derlemeyi önler)
    if OUT_HEADER.exists() and OUT_HEADER.read_text(encoding="utf-8") == content:
        print(f"[embed_web] Guncel: {OUT_HEADER}")
        return

    OUT_HEADER.write_text(content, encoding="utf-8")
    print(f"[embed_web] Uretildi: {OUT_HEADER}")


generate_header()
