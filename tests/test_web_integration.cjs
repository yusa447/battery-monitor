// Tests actual model/app/UI code with a mock DOM; layout is tested separately in Chromium.
const fs=require('node:fs'),vm=require('node:vm'),assert=require('node:assert/strict');
class Element {
  constructor(){this.children=[];this.text='';this.style={};this.attrs={};this.hidden=false;this.classes=new Set();this.listeners={};this.classList={add:(...a)=>a.forEach(x=>this.classes.add(x)),remove:(...a)=>a.forEach(x=>this.classes.delete(x)),contains:x=>this.classes.has(x)};}
  set textContent(x){this.text=String(x);this.children=[];}get textContent(){return this.text+this.children.map(x=>x.textContent).join('');}
  appendChild(x){this.children.push(x);return x;}setAttribute(k,v){this.attrs[k]=String(v);}removeAttribute(k){delete this.attrs[k];}getAttribute(k){return this.attrs[k]??null;}addEventListener(k,v){this.listeners[k]=v;}
}
const ids=new Map([...fs.readFileSync('web/index.html','utf8').matchAll(/id="([^"]+)"/g)].map(x=>[x[1],new Element()]));
const tags=new Map();const document={readyState:'loading',getElementById:x=>ids.get(x)||null,querySelector:x=>{if(!tags.has(x))tags.set(x,new Element());return tags.get(x);},createElement:()=>new Element(),createTextNode:x=>{const e=new Element();e.textContent=x;return e;},addEventListener(){}};
let clock=0,payload,failure=null,fetchCalls=0;let timerId=0;const timers=new Map();
class FakeDate extends Date{static now(){return clock;}}
const c={console,document,Date:FakeDate,AbortController,Error,fetch:async()=>{fetchCalls++;if(failure)throw new Error(failure);return{ok:true,json:async()=>payload};},setTimeout:f=>{timers.set(++timerId,f);return timerId;},clearTimeout:id=>timers.delete(id)};c.window=c;vm.createContext(c);
for(const file of ['model','ui','app'])vm.runInContext(fs.readFileSync('web/'+file+'.js','utf8'),c);
const valid={schema_version:1,estimated:true,measurement_ok:true,error:'none',voltage:3.78,percentage:47,charge_state:'unknown',battery_present:null,sample_id:1,age_ms:0,adc_mv:803,unfiltered_voltage:3.78,leds_enabled:true,led_count:2};
(async()=>{
  payload={...valid};await c.pollBattery();assert.equal(ids.get('percentage').textContent,'47');assert.equal(ids.get('voltage').textContent,'3.78 V');assert.equal(ids.get('led-count').textContent,'2 / 4 LED');
  payload={...valid,sample_id:2,measurement_ok:false,error:'invalid_adc',voltage:null,percentage:null,led_count:0};await c.pollBattery();assert.equal(ids.get('percentage').textContent,'--');assert.equal(ids.get('voltage').textContent,'--');assert.equal(ids.get('led-count').textContent,'0 / 4 LED');
  payload={...valid,sample_id:3};await c.pollBattery();assert.equal(ids.get('percentage').textContent,'47');
  failure='Network error';await c.pollBattery();assert.equal(ids.get('voltage').textContent,'--');assert.match(ids.get('connection-text').textContent,/Çevrimdışı/);assert.equal(ids.get('led-count').textContent,'--');
  failure=null;payload={...valid,sample_id:4};await c.pollBattery();assert.equal(ids.get('voltage').textContent,'3.78 V');
  clock=4001;await c.pollBattery();assert.equal(ids.get('percentage').textContent,'--');assert.match(ids.get('notice-text').textContent,/ilerlemiyor/);
  payload={...valid,sample_id:5,measurement_ok:false,error:'stale',age_ms:3500,voltage:null,percentage:null,led_count:0};await c.pollBattery();assert.equal(ids.get('voltage').textContent,'--');
  payload={...valid,sample_id:6};await c.pollBattery();assert.equal(ids.get('percentage').textContent,'47');
  for(const [percent,count] of [[0,0],[1,1],[25,1],[26,2],[50,2],[51,3],[75,3],[76,4],[100,4]]) {
    payload={...valid,percentage:percent,led_count:count,sample_id:7+percent};await c.pollBattery();assert.equal(ids.get('percentage').textContent,String(percent));assert.equal(ids.get('led-count').textContent,count+' / 4 LED');
  }
  for(const bad of [{led_count:3},{leds_enabled:'true'},{voltage:4.5},{battery_present:false}]) {
    assert.throws(()=>c.BatteryModel.validate({...valid,...bad}));
  }
  // Full never forces percentage=100; animation only while charging.
  c.BatteryUI.render({...valid,percentage:94,charge_state:'full',led_count:4});
  assert.equal(ids.get('percentage').textContent,'94');assert(!ids.get('battery').classList.contains('is-charging'));
  c.BatteryUI.render({...valid,percentage:12,charge_state:'charging',led_count:1});
  assert(ids.get('battery').classList.contains('is-charging'));assert(ids.get('battery').classList.contains('is-low'));
  console.log('PASS: actual model -> app -> UI; 17 requests, LED boundaries, invalid/removal/recovery/offline/stuck/stale, charge rendering.');
})().catch(e=>{console.error(e);process.exitCode=1});
