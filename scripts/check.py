#!/usr/bin/env python3
"""Host regression checks; real ESP32 build is a separate PlatformIO command."""
from pathlib import Path
import os
import shutil
import subprocess
import tempfile

ROOT=Path(__file__).resolve().parents[1]
os.chdir(ROOT)

def run(args):
    print('+', ' '.join(map(str,args)), flush=True)
    subprocess.run(list(map(str,args)),check=True)

compiler=shutil.which('g++') or shutil.which('clang++')
if not compiler: raise SystemExit('g++ or clang++ is required for host tests')
with tempfile.TemporaryDirectory(prefix='battery-led-tests-') as td:
    td=Path(td)
    common=[compiler,'-std=c++17','-Wall','-Wextra','-Werror','-Ifirmware/lib/BatteryCore/src']
    for name, sources in [
        ('core',['firmware/lib/BatteryCore/src/BatteryCore.cpp','tests/test_battery_core.cpp']),
        ('json',['firmware/lib/BatteryCore/src/BatteryJson.cpp','tests/test_battery_json.cpp']),
        ('measurement_leds',['firmware/lib/BatteryCore/src/BatteryCore.cpp',
         'firmware/lib/BatteryCore/src/BatteryJson.cpp','firmware/src/measurement.cpp',
         'firmware/src/battery_leds.cpp','tests/test_measurement_leds.cpp'])]:
        exe=td/name
        run(common+['-Itests/fakes','-Ifirmware/include']+sources+['-o',exe])
        run([exe])
    # Isolated optional-pin config; delivered config remains all -1.
    cfg=(ROOT/'firmware/include/config.h').read_text()
    for field,pin in [('PIN_CHARGING',26),('PIN_STANDBY',27),('PIN_BATTERY_DETECT',32)]:
        cfg=cfg.replace(field+' = -1',field+' = '+str(pin))
    (td/'config.h').write_text(cfg)
    run(common+['-Itests/fakes','-I'+str(td),'-Ifirmware/include',
        'firmware/lib/BatteryCore/src/BatteryCore.cpp','firmware/src/measurement.cpp',
        'tests/test_charge_signals.cpp','-o',td/'charge'])
    run([td/'charge'])
    # Disabled LED build must never configure or write output GPIOs.
    cfg=(ROOT/'firmware/include/config.h').read_text().replace('LEVEL_LEDS_ENABLED = true','LEVEL_LEDS_ENABLED = false')
    (td/'config.h').write_text(cfg)
    (td/'disabled.cpp').write_text('''#include <assert.h>
#include "Arduino.h"
#include "measurement.h"
#include "battery_leds.h"
uint32_t fakeMilliVolts[64]; unsigned fakeReadIndex=0;
int fakeMode[40],fakeOutput[40],fakeInput[40],fakeReadPins[40];
int fakeResolution=0,fakeAttenuation=0,fakeAdcPin=0;
int main(){for(auto& x:fakeMode)x=-1; for(auto& x:fakeOutput)x=-1;
for(auto& x:fakeMilliVolts)x=893;
beginMeasurement();beginLevelLeds();sampleBattery(100);updateLevelLeds(100);
assert(activeLevelLedCount()==0);
for(int p:{18,19,23,25}){assert(fakeMode[p]==-1);assert(fakeOutput[p]==-1);}}
'''.replace('#include <assert.h>','#include <assert.h>\n#include <initializer_list>'))
    run(common+['-Itests/fakes','-I'+str(td),'-Ifirmware/include',
        'firmware/lib/BatteryCore/src/BatteryCore.cpp','firmware/src/measurement.cpp',
        'firmware/src/battery_leds.cpp',td/'disabled.cpp','-o',td/'disabled'])
    run([td/'disabled'])
run(['node','tests/test_web_client.mjs'])
run(['node','tests/test_web_integration.cjs'])
run(['python3','firmware/scripts/embed_web.py'])
print('PASS: all host regression checks (hardware accuracy requires a multimeter).')
