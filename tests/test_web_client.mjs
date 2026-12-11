// tests/test_web_client.mjs - model.js ve app.js birim testleri (Görev 2)
import assert from "node:assert/strict";
import fs from "node:fs";
import vm from "node:vm";

const sandbox = {
  window: {},
  document: {
    readyState: "complete",
    getElementById: () => ({ addEventListener: () => {} }),
    addEventListener: () => {},
  },
  console,
  setTimeout,
  clearTimeout,
  Date,
  AbortController,
};
sandbox.window = sandbox;

// model.js yükle
const modelCode = fs.readFileSync("web/model.js", "utf8");
vm.runInNewContext(modelCode, sandbox);

const { BatteryModel } = sandbox.window;

// 1. Geçerli veri testi
const validPayload = {
  schema_version: 1,
  estimated: true,
  measurement_ok: true,
  error: "none",
  voltage: 3.92,
  percentage: 75,
  charge_state: "not_charging",
  battery_present: null,
  sample_id: 3,
  age_ms: 250,
  adc_mv: 827,
  unfiltered_voltage: 3.925,
};
assert.deepEqual(BatteryModel.validate(validPayload), validPayload);

// 2. Geçersiz ölçümde -1 yasak, null zorunlu testi
assert.throws(() => {
  BatteryModel.validate({
    ...validPayload,
    measurement_ok: false,
    error: "invalid_adc",
    voltage: null,
    percentage: -1,
  });
}, /null olmalıdır/);

// 3. Geçersiz ölçümün doğru null hali
const invalidOkPayload = {
  ...validPayload,
  measurement_ok: false,
  error: "invalid_adc",
  voltage: null,
  percentage: null,
};
assert.deepEqual(BatteryModel.validate(invalidOkPayload), invalidOkPayload);

// 4. Bayat age_ms (>3000) ile measurement_ok=true çelişkisi
assert.throws(() => {
  BatteryModel.validate({ ...validPayload, age_ms: 3500 });
}, /bayat veya örneksiz/);

console.log("Tum JavaScript model.js dogrulama testleri basariyla gecti.");

// LED extension must describe the same percentage as the hardware output.
assert.deepEqual(BatteryModel.validate({...validPayload,leds_enabled:true,led_count:3}),
  {...validPayload,leds_enabled:true,led_count:3});
assert.throws(()=>BatteryModel.validate({...validPayload,leds_enabled:true,led_count:4}), /tutarsız/);
assert.deepEqual(BatteryModel.validate({...invalidOkPayload,leds_enabled:true,led_count:0}),
  {...invalidOkPayload,leds_enabled:true,led_count:0});
assert.throws(()=>BatteryModel.validate({...invalidOkPayload,leds_enabled:true,led_count:1}), /tutarsız/);
