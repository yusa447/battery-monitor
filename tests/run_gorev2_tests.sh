#!/usr/bin/env bash
set -euo pipefail

echo "=== 1. Python Sanal Ortam (venv) ve embed_web.py Testi ==="
python3 -m venv .venv
source .venv/bin/activate
python -m pip install --upgrade pip platformio -q

# Görev 1 dosyaları henüz yoksa geçici boş yer tutucularla gömme testi yap
CREATED_TEMP=()
for f in web/index.html web/style.css web/ui.js; do
  if [ ! -f "$f" ]; then
    touch "$f"
    CREATED_TEMP+=("$f")
  fi
done

python firmware/scripts/embed_web.py

# Geçici oluşturulan boş dosyaları temizle (git kirlenmesin)
for f in "${CREATED_TEMP[@]:-}"; do
  [ -n "$f" ] && rm -f "$f"
done

echo "=== 2. C++ BatteryJson Birim Testi ==="
g++ -std=c++17 -Wall -Wextra -Ifirmware/lib/BatteryCore/src \
  firmware/lib/BatteryCore/src/BatteryJson.cpp \
  tests/test_battery_json.cpp \
  -o /tmp/test_battery_json
/tmp/test_battery_json

echo "=== 3. JavaScript model.js Birim Testi ==="
node tests/test_web_client.mjs

echo "=== Tum yerel testler basariyla tamamlandi! ==="
