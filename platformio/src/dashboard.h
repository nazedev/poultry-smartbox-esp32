#pragma once

static const char dashboard[] PROGMEM = R"HTML(<!doctype html>
<html lang="id">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>POULTRY SMARTBOX</title>
  <style>
    body{font:1rem/1.45 system-ui,sans-serif;background:#eef5ee;color:#173522;max-width:52rem;margin:auto;padding:1rem}
    section{background:#fff;border-radius:.9rem;padding:1rem 1.2rem;margin:1rem 0;box-shadow:0 1px 4px rgba(0,0,0,.07)}
    h1{margin:.2rem 0 .4rem;font-size:1.55rem} h2{margin-top:0;font-size:1.1rem}
    dl{display:grid;grid-template-columns:1fr 1fr;gap:.45rem 1rem;margin:0}
    dt{font-weight:700} dd{margin:0;word-break:break-word}
    .note{font-size:.88rem;color:#475569;margin:.4rem 0 .7rem}
    .warn{background:#fff3cd;color:#856404;padding:.65rem .85rem;border-radius:.5rem;margin:.5rem 0;font-weight:600}
    .err{background:#f8d7da;color:#721c24;padding:.65rem .85rem;border-radius:.5rem;margin:.5rem 0;font-weight:600}
    .ok{background:#d4edda;color:#155724;padding:.65rem .85rem;border-radius:.5rem;margin:.5rem 0;font-weight:600}
    .badge{display:inline-block;padding:.2rem .65rem;border-radius:999px;font-weight:700;font-size:.88rem}
    .row{display:flex;flex-wrap:wrap;gap:.5rem;align-items:center;margin:.5rem 0}
    button{padding:.45rem .75rem;border-radius:.45rem;font:inherit;background:#145a36;color:#fff;border:none;cursor:pointer;font-weight:600}
    button.sec{background:#0f766e} button.alt{background:#334155}
    a{color:#145a36;font-weight:600}
    img{max-width:100%;border-radius:.5rem;display:block;margin-top:.6rem}
    @media(max-width:600px){dl{grid-template-columns:1fr}}
  </style>
</head>
<body>
  <h1>POULTRY SMARTBOX</h1>
  <p id="connStatus" class="warn" role="status">Menunggu data sensor...</p>
  <p id="netStatus" class="note">Memeriksa jaringan...</p>

  <section>
    <h2>1. Gas MQ-135 &amp; NH&#8323;</h2>
    <p id="gasNotice" class="warn">Menunggu pembacaan gas...</p>
    <dl id="gasValues"></dl>
  </section>

  <section>
    <h2>2. Prediksi Edge AI / ML</h2>
    <p>Status: <span id="mlBadge" class="badge warn">Menunggu</span> <span id="mlMeta" class="note"></span></p>
    <dl id="mlValues"></dl>
  </section>

  <section>
    <h2>3. Data Sensor &amp; Output</h2>
    <dl id="sensorValues"></dl>
    <div class="row" style="margin-top:.75rem">
      <button type="button" class="sec" onclick="syncRtcTime(false)">Cocokkan Jam RTC</button>
      <a href="/telemetry" target="_blank" rel="noopener">JSON /telemetry</a>
      <span id="rtcSyncMsg" class="note" style="margin:0"></span>
    </div>
  </section>

  <section>
    <h2>4. Uji Volume Buzzer (GPIO26)</h2>
    <div class="row">
      <button type="button" onclick="testBuzzer('tone2500')">Tes 2500 Hz</button>
      <button type="button" class="sec" onclick="testBuzzer('tone4000')">Tes 4000 Hz</button>
      <button type="button" class="alt" onclick="testBuzzer('dc')">Tes Aktif (DC HIGH)</button>
    </div>
    <p id="buzzStatus" class="note">Mode aktif: -</p>
  </section>

  <section>
    <h2>5. Kamera ESP32-CAM (Live Stream)</h2>
    <div class="row">
      <button type="button" id="camModeBtn" onclick="toggleCamMode()">Mode: Live Stream</button>
      <button type="button" class="sec" onclick="autoDiscoverCamera('', true)">Cari Ulang Kamera</button>
      <button type="button" onclick="controlCamLamp(true)">Nyalakan Lampu (3 dtk)</button>
      <button type="button" class="alt" onclick="controlCamLamp(false)">Matikan Lampu</button>
    </div>
    <p id="camLinks" class="note"></p>
    <p id="camStatus" class="note">Mencari kamera otomatis...</p>
    <div id="camBox"></div>
    <details style="margin-top:.6rem">
      <summary class="note" style="cursor:pointer;margin:0">Atur IP Kamera Manual (opsional)</summary>
      <form id="camManualForm" class="row" style="margin-top:.4rem">
        <input id="camManualInput" size="24" placeholder="http://10.238.109.129" style="padding:.4rem;border:1px solid #cbd5e1;border-radius:.4rem">
        <button type="submit">Simpan</button>
      </form>
    </details>
  </section>

<script>
const connEl = document.getElementById('connStatus');
const netEl = document.getElementById('netStatus');
const gasNoticeEl = document.getElementById('gasNotice');
const gasEl = document.getElementById('gasValues');
const mlBadgeEl = document.getElementById('mlBadge');
const mlMetaEl = document.getElementById('mlMeta');
const mlEl = document.getElementById('mlValues');
const sensorEl = document.getElementById('sensorValues');
const buzzStatusEl = document.getElementById('buzzStatus');
const rtcSyncMsgEl = document.getElementById('rtcSyncMsg');
const camLinksEl = document.getElementById('camLinks');
const camStatusEl = document.getElementById('camStatus');
const camBoxEl = document.getElementById('camBox');

let lastUptime = null;
let staleCycles = 0;
let autoRtcAttempted = false;
let activeCamBase = localStorage.getItem('smartbox_cam_base') || '';
let scanningCam = false;
let camLiveMode = true;
let streamMountedFor = '';

const camModeBtnEl = document.getElementById('camModeBtn');
const camManualInputEl = document.getElementById('camManualInput');
if (activeCamBase) camManualInputEl.value = activeCamBase;

async function controlCamLamp(on) {
  if (!activeCamBase) {
    camStatusEl.textContent = 'Kamera belum terhubung untuk menyalakan lampu.';
    return;
  }
  const path = on ? '/lampu/nyala' : '/lampu/mati';
  camStatusEl.textContent = on ? 'Menyalakan lampu flash kamera (3 dtk)...' : 'Mematikan lampu kamera...';
  try {
    await fetch(activeCamBase + path, { method: 'POST', mode: 'no-cors', cache: 'no-store' });
    camStatusEl.textContent = on ? `Lampu flash dinyalakan (3 dtk) · ${activeCamBase}` : `Lampu flash dimatikan · ${activeCamBase}`;
  } catch (err) {
    camStatusEl.textContent = `Gagal kontrol lampu: ${err.message}`;
  }
}

function toggleCamMode() {
  camLiveMode = !camLiveMode;
  camModeBtnEl.textContent = camLiveMode ? 'Mode: Live Stream' : 'Mode: Foto Berkala';
  streamMountedFor = '';
  if (activeCamBase) {
    if (camLiveMode) mountLiveStream(activeCamBase);
    else pollCameraOnce();
  }
}

function mountLiveStream(baseUrl) {
  if (streamMountedFor === baseUrl && camBoxEl.querySelector('img')) return;
  const img = new Image();
  img.alt = 'Live Stream ESP32-CAM';
  const streamUrl = baseUrl + ':81/stream?_=' + Date.now();
  img.onload = () => {
    camStatusEl.textContent = `Live Stream aktif (${baseUrl}:81/stream)`;
  };
  img.onerror = () => {
    if (streamMountedFor === baseUrl) {
      streamMountedFor = '';
      camStatusEl.textContent = `Stream terputus, mencoba ulang (${baseUrl})...`;
    }
  };
  img.src = streamUrl;
  streamMountedFor = baseUrl;
  camBoxEl.replaceChildren(img);
  camStatusEl.textContent = `Memuat Live Stream (${baseUrl}:81/stream)...`;
}

document.getElementById('camManualForm').addEventListener('submit', async (e) => {
  e.preventDefault();
  let v = (camManualInputEl.value || '').trim().replace(/\/+$/, '');
  if (v && !/^https?:\/\//i.test(v)) v = 'http://' + v;
  if (!v) return;
  activeCamBase = v;
  streamMountedFor = '';
  localStorage.setItem('smartbox_cam_base', v);
  updateCamLinks(v);
  if (camLiveMode) {
    mountLiveStream(v);
  } else {
    camStatusEl.textContent = `Menguji ${v}...`;
    try {
      await setFoundCam(v);
    } catch {
      camBoxEl.replaceChildren();
      camStatusEl.textContent = `Gagal memuat ${v}/foto`;
    }
  }
});

const fmt = (v, unit = '') => (v === null || v === undefined) ? 'Tidak tersedia' : `${v}${unit}`;

function updateCamLinks(base) {
  if (!base) { camLinksEl.textContent = ''; return; }
  camLinksEl.innerHTML = '';
  for (const [path, label] of [['/foto', 'Foto'], ['/stream', 'Live Stream'], ['/status', 'Status']]) {
    const a = document.createElement('a');
    a.href = base + path;
    a.target = '_blank';
    a.rel = 'noopener';
    a.textContent = label;
    camLinksEl.appendChild(a);
    if (path !== '/status') camLinksEl.append(' · ');
  }
}

function probeImg(baseUrl, timeoutMs = 2200) {
  return new Promise((resolve, reject) => {
    const img = new Image();
    const t = setTimeout(() => { img.src = ''; reject(new Error('timeout')); }, timeoutMs);
    img.onload = () => { clearTimeout(t); resolve(img); };
    img.onerror = () => { clearTimeout(t); reject(new Error('error')); };
    img.src = baseUrl + '/foto?_=' + Date.now();
  });
}

async function probeCamStatus(baseUrl, timeoutMs = 850) {
  const ctrl = new AbortController();
  const t = setTimeout(() => ctrl.abort(), timeoutMs);
  try {
    const res = await fetch(baseUrl + '/status', { cache: 'no-store', signal: ctrl.signal });
    if (!res.ok) return null;
    const j = await res.json();
    if (j && ('camera_initialized' in j || j.snapshot_path === '/foto')) {
      return { url: baseUrl, ok: j.camera_initialized !== false, code: j.camera_init_code };
    }
  } catch {} finally { clearTimeout(t); }
  return null;
}

async function setFoundCam(url) {
  const img = await probeImg(url, 2200);
  activeCamBase = url;
  localStorage.setItem('smartbox_cam_base', url);
  camManualInputEl.value = url;
  updateCamLinks(url);
  if (camLiveMode) {
    mountLiveStream(url);
    return;
  }
  img.alt = 'Snapshot ESP32-CAM';
  camBoxEl.replaceChildren(img);
  camStatusEl.textContent = `Kamera terhubung (${url}) · ${new Date().toLocaleTimeString('id-ID')}`;
}

async function autoDiscoverCamera(extraUrl = '', forceScan = false) {
  if (scanningCam) return false;
  scanningCam = true;
  if (forceScan) {
    activeCamBase = '';
    localStorage.removeItem('smartbox_cam_base');
  }
  camStatusEl.textContent = 'Mencari kamera otomatis...';

  const quick = [extraUrl, activeCamBase, 'http://poultry-cam.local', 'http://192.168.8.50', 'http://192.168.8.2']
    .map(v => (v || '').trim().replace(/\/+$/, ''))
    .filter((v, i, a) => v && a.indexOf(v) === i);

  for (const c of quick) {
    try {
      await setFoundCam(c);
      scanningCam = false;
      return true;
    } catch {}
  }

  // Scan subnet /24 (memecah blokir mDNS .local di hotspot HP) dimulai dari IP terdekat ESP32
  const host = window.location.hostname || '';
  const m = host.match(/^(\d+)\.(\d+)\.(\d+)\.(\d+)$/);
  if (m && !(m[1] === '192' && m[2] === '168' && m[3] === '8')) {
    const prefix = `http://${m[1]}.${m[2]}.${m[3]}.`;
    const myLast = Number(m[4]);
    const targets = [];
    for (let d = 1; d < 255; d++) {
      if (myLast + d <= 254) targets.push(prefix + (myLast + d));
      if (myLast - d >= 2) targets.push(prefix + (myLast - d));
    }
    const BATCH = 32;
    for (let i = 0; i < targets.length; i += BATCH) {
      camStatusEl.textContent = `Memindai kamera di jaringan (${Math.min(100, Math.round((i / targets.length) * 100))}%)...`;
      const chunk = targets.slice(i, i + BATCH);
      const hits = await Promise.all(chunk.map(u => probeCamStatus(u, 850)));
      const found = hits.find(Boolean);
      if (found) {
        activeCamBase = found.url;
        localStorage.setItem('smartbox_cam_base', found.url);
        camManualInputEl.value = found.url;
        updateCamLinks(found.url);
        if (!found.ok) {
          camBoxEl.replaceChildren();
          camStatusEl.textContent = `ESP32-CAM ketemu di ${found.url}, tapi kamera OV2640 gagal init (cek soket/daya 5V).`;
          scanningCam = false;
          return true;
        }
        try {
          await setFoundCam(found.url);
          scanningCam = false;
          return true;
        } catch {}
      }
    }
  }

  scanningCam = false;
  return false;
}

async function syncRtcTime(isAuto) {
  const n = new Date();
  const qs = `y=${n.getFullYear()}&mo=${n.getMonth() + 1}&d=${n.getDate()}&h=${n.getHours()}&mi=${n.getMinutes()}&s=${n.getSeconds()}`;
  if (!isAuto) rtcSyncMsgEl.textContent = 'Menyelaraskan RTC...';
  try {
    const res = await fetch('/set_time?' + qs, { cache: 'no-store' });
    const data = await res.json();
    if (res.ok && data.status === 'ok') {
      rtcSyncMsgEl.textContent = `RTC tersinkron: ${data.timestamp}`;
    } else {
      rtcSyncMsgEl.textContent = `Gagal sinkron: ${data.reason || 'error'}`;
    }
  } catch (err) {
    rtcSyncMsgEl.textContent = `Gagal: ${err.message}`;
  }
}

function parseIsoLocalMs(ts) {
  if (!ts || typeof ts !== 'string') return NaN;
  const p = ts.split(/[-T:]/).map(Number);
  if (p.length !== 6 || p.some(Number.isNaN)) return NaN;
  return new Date(p[0], p[1] - 1, p[2], p[3], p[4], p[5]).getTime();
}

function renderList(container, rows) {
  container.replaceChildren();
  for (const [k, v] of rows) {
    const dt = document.createElement('dt');
    const dd = document.createElement('dd');
    dt.textContent = k;
    dd.textContent = v;
    container.append(dt, dd);
  }
}

function markStale(reason) {
  connEl.className = 'err';
  connEl.textContent = reason;
}

async function testBuzzer(mode) {
  buzzStatusEl.textContent = `Mengirim tes (${mode})...`;
  try {
    const res = await fetch('/buzzer_test?mode=' + encodeURIComponent(mode), { cache: 'no-store' });
    const data = await res.json();
    buzzStatusEl.textContent = `Mode aktif: ${data.buzzer_mode} (${data.buzzer_hz} Hz) — Beep 400 ms`;
  } catch (err) {
    buzzStatusEl.textContent = `Gagal tes buzzer: ${err.message}`;
  }
}

async function pollTelemetry() {
  const ctrl = new AbortController();
  const timer = setTimeout(() => ctrl.abort(), 2500);
  try {
    const res = await fetch('/telemetry', { cache: 'no-store', signal: ctrl.signal });
    if (!res.ok) throw new Error('HTTP ' + res.status);
    const d = await res.json();

    if (lastUptime !== null) {
      if (d.uptime_ms < lastUptime) staleCycles = 0;
      else if (d.uptime_ms === lastUptime) staleCycles++;
      else staleCycles = 0;
    }
    lastUptime = d.uptime_ms;

    if (staleCycles >= 3) {
      markStale(`Data macet (${staleCycles} siklus)`);
    } else {
      connEl.className = 'ok';
      connEl.textContent = `Terhubung · ${new Date().toLocaleTimeString('id-ID')} (uptime ${Math.floor(d.uptime_ms / 1000)} dtk)`;
    }

    netEl.textContent =
      `Wi-Fi "${d.sta_ssid}": ${d.sta_connected ? d.sta_ip : 'menghubungkan...'} | AP: ${d.ap_ip}`;

    const ppmVal = (typeof d.nh3_ppm_estimate === 'number') ? `${d.nh3_ppm_estimate.toFixed(2)} ppm` : 'Tidak tersedia';

    if (d.nh3_ppm_estimate === null) {
      gasNoticeEl.className = 'warn';
      gasNoticeEl.textContent = 'Data gas tidak tersedia';
    } else if (d.nh3_status === 'KRITIS' || d.nh3_status === 'BAHAYA') {
      gasNoticeEl.className = 'err';
      gasNoticeEl.textContent = `${d.nh3_status} · NH₃ ${ppmVal} — Buzzer AKTIF`;
    } else if (d.nh3_status === 'WASPADA') {
      gasNoticeEl.className = 'warn';
      gasNoticeEl.textContent = `WASPADA · NH₃ ${ppmVal} — Buzzer AKTIF`;
    } else {
      gasNoticeEl.className = 'ok';
      gasNoticeEl.textContent = `NORMAL · NH₃ ${ppmVal}`;
    }

    renderList(gasEl, [
      ['Estimasi NH₃', ppmVal],
      ['Status Gas', d.nh3_status],
      ['Alarm Buzzer', d.alarm === null ? 'Tidak tersedia' : (d.alarm ? 'AKTIF (>= 10 ppm)' : 'Nonaktif (< 10 ppm)')],
      ['ADC / Vout', (d.mq_raw === null) ? 'Tidak tersedia' : `${d.mq_raw} (${fmt(d.mq_vout_v, ' V')})`],
      ['Resistansi Rs', (d.mq_rs_ohm === null) ? 'Tidak tersedia' : `${d.mq_rs_ohm} Ω (Rs/Ro = ${fmt(d.mq_ratio)})`],
    ]);

    const pred = d.prediction;
    mlBadgeEl.textContent = pred || 'MENUNGGU';
    mlBadgeEl.className = 'badge ' + (pred === 'NORMAL' ? 'ok' : pred === 'WASPADA' ? 'warn' : pred === 'KRITIS' ? 'err' : 'warn');
    mlMetaEl.textContent = pred
      ? `Keyakinan ${d.prediction_confidence !== null ? Math.round(d.prediction_confidence * 100) + '%' : '-'}`
      : '';

    renderList(mlEl, [
      ['Prediksi ML', pred === null ? 'Tidak tersedia' : pred],
      ['Keyakinan', pred === null || d.prediction_confidence === null ? '-' : `${Math.round(d.prediction_confidence * 100)}%`],
    ]);

    const dhtText = d.dht_valid
      ? `${fmt(d.temp_c, ' °C')} / ${fmt(d.humidity_pct, ' %')}`
      : 'Tidak tersedia';

    let cekText = 'BELUM (LED Merah)';
    if (d.ack) {
      const rem = (typeof d.ack_remaining_s === 'number') ? d.ack_remaining_s : 0;
      const jam = Math.floor(rem / 3600);
      const mnt = Math.ceil((rem % 3600) / 60);
      cekText = `SUDAH (LED Hijau · reset ${jam}j ${mnt}m)`;
    }

    if (!autoRtcAttempted) {
      autoRtcAttempted = true;
      const rtcMs = parseIsoLocalMs(d.timestamp);
      const driftSec = Number.isFinite(rtcMs) ? Math.abs(Date.now() - rtcMs) / 1000 : 99999;
      if (d.rtc_status !== 'read_ok' || d.rtc_sync_source === 'compile_fallback' || driftSec > 60) {
        syncRtcTime(true);
      }
    }

    renderList(sensorEl, [
      ['Suhu & Kelembapan', dhtText],
      ['Waktu RTC', fmt(d.timestamp)],
      ['Cahaya', `${d.light_category} (DO=${fmt(d.light_raw)})`],
      ['Pintu IR', `${d.door_status} (level=${fmt(d.ir_level)})`],
      ['Cek Alat (ACK)', cekText],
    ]);

    if (d.cam_url && activeCamBase !== d.cam_url) {
      activeCamBase = d.cam_url;
      localStorage.setItem('smartbox_cam_base', activeCamBase);
      camManualInputEl.value = activeCamBase;
      updateCamLinks(activeCamBase);
    }

    buzzStatusEl.textContent = `Mode aktif: ${d.buzzer_mode} (${d.buzzer_hz} Hz)`;
  } catch (err) {
    markStale(`Koneksi terputus (${err.message})`);
  } finally {
    clearTimeout(timer);
    setTimeout(pollTelemetry, 3000);
  }
}

async function pollCameraOnce() {
  if (scanningCam) return;
  if (!activeCamBase) {
    const ok = await autoDiscoverCamera();
    if (!ok) {
      camBoxEl.replaceChildren();
      camStatusEl.textContent = 'Kamera tidak merespons di jaringan. Klik "Cari Ulang Kamera" atau cek di menu IP Manual.';
    }
    return;
  }
  if (camLiveMode) {
    updateCamLinks(activeCamBase);
    mountLiveStream(activeCamBase);
    return;
  }
  try {
    await setFoundCam(activeCamBase);
  } catch {
    const ok = await autoDiscoverCamera();
    if (!ok) {
      camBoxEl.replaceChildren();
      camStatusEl.textContent = 'Kamera tidak merespons. Mencari ulang...';
    }
  }
}

async function pollCamera() {
  await pollCameraOnce();
  setTimeout(pollCamera, 4000);
}

pollTelemetry();
pollCamera();
</script>
</body>
</html>)HTML";
