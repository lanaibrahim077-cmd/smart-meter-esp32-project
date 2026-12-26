#pragma once
#include <Arduino.h>

const char MAIN_page[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="id">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>POWER MONITOR</title>
<style>
* { box-sizing: border-box; margin: 0; padding: 0; }
body { padding: 20px 14px; background: #090d16; color: #e2e8f0; font-family: -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif; min-height: 100vh; }
.container { max-width: 620px; margin: auto; }
header { text-align: center; margin-bottom: 22px; }
h1 { font-size: 26px; font-weight: 900; letter-spacing: 3px; color: #ffffff; }
.status-badge { display: inline-flex; align-items: center; gap: 6px; padding: 4px 12px; margin-top: 8px; border-radius: 999px; background: rgba(16,185,129,0.12); border: 1px solid rgba(16,185,129,0.3); color: #34d399; font-size: 11px; font-weight: 600; letter-spacing: 0.5px; }
.dot { width: 6px; height: 6px; border-radius: 50%; background: #34d399; box-shadow: 0 0 8px #34d399; }
.grid { display: grid; grid-template-columns: repeat(2, minmax(0, 1fr)); gap: 12px; margin-bottom: 14px; }
.card { background: #111827; border: 1px solid #1f293d; border-radius: 14px; padding: 15px; position: relative; overflow: hidden; }
.card-label { font-size: 10px; font-weight: 700; letter-spacing: 1px; margin-bottom: 8px; display: flex; justify-content: space-between; }
.card-sub { color: #475569; font-size: 9px; font-weight: 500; }
.card-body { display: flex; align-items: baseline; gap: 4px; }
.value { font-size: clamp(22px, 5vw, 28px); font-weight: 800; color: #ffffff; }
.unit { font-size: 12px; font-weight: 700; }
.card-current { border-top: 3px solid #38bdf8; } .card-current .card-label, .card-current .unit { color: #38bdf8; }
.card-voltage { border-top: 3px solid #fbbf24; } .card-voltage .card-label, .card-voltage .unit { color: #fbbf24; }
.card-power { border-top: 3px solid #f97316; } .card-power .card-label, .card-power .unit { color: #f97316; }
.card-energy { border-top: 3px solid #10b981; } .card-energy .card-label, .card-energy .unit { color: #10b981; }
.panel { background: #111827; border: 1px solid #1f293d; border-radius: 14px; padding: 16px; margin-bottom: 12px; }
.panel-title { font-size: 11px; font-weight: 700; color: #94a3b8; letter-spacing: 1px; margin-bottom: 12px; text-transform: uppercase; }
.bar { width: 100%; height: 10px; background: #090d16; border-radius: 8px; overflow: hidden; margin-top: 8px; border: 1px solid #1e293b; }
.fill { width: 0%; height: 100%; background: #10b981; transition: width 0.4s ease; }
.cost-box { display: flex; justify-content: space-between; align-items: center; background: #0d1322; border: 1px dashed #243148; border-radius: 10px; padding: 10px 14px; margin-top: 10px; font-size: 12px; }
.cost-val { font-weight: 800; color: #38bdf8; font-size: 14px; }
.form-group { margin-bottom: 10px; }
label { display: block; font-size: 10px; color: #64748b; margin-bottom: 5px; font-weight: 600; }
input, select { width: 100%; padding: 10px 12px; border-radius: 8px; border: 1px solid #1e293b; background: #090d16; color: #f8fafc; font-size: 13px; outline: none; }
input:focus, select:focus { border-color: #3b82f6; }
.row-flex { display: flex; gap: 8px; }
.chips-group { display: flex; gap: 6px; margin-bottom: 10px; }
.chip { background: #1e293b; color: #94a3b8; border: none; padding: 6px 10px; border-radius: 6px; font-size: 10px; font-weight: 700; cursor: pointer; }
.chip:hover { background: #334155; color: #fff; }
button.btn-primary { width: 100%; padding: 11px; border: 0; border-radius: 8px; background: #2563eb; color: white; font-weight: 700; font-size: 12px; letter-spacing: 0.5px; cursor: pointer; }
button.btn-primary:hover { background: #1d4ed8; }
.relay-status { font-size: 15px; font-weight: 800; color: #34d399; margin-bottom: 10px; }
.note { color: #64748b; font-size: 10px; line-height: 1.4; }
</style>
</head>
<body>
<div class="container">
<header>
  <h1>POWER MONITOR</h1>
  <div class="status-badge" id="systemStatus"><span class="dot"></span> SYSTEM ONLINE</div>
</header>

<div class="grid">
  <div class="card card-current">
    <div class="card-label"><span>ARUS BEBAN (I)</span><span class="card-sub">ACS712 5A</span></div>
    <div class="card-body"><span class="value" id="current">0.00</span><span class="unit">A</span></div>
  </div>
  <div class="card card-voltage">
    <div class="card-label"><span>TEGANGAN (V)</span><span class="card-sub">ZMPT101B</span></div>
    <div class="card-body"><span class="value" id="voltage">0.0</span><span class="unit">V</span></div>
  </div>
  <div class="card card-power">
    <div class="card-label"><span>DAYA</span><span class="card-sub" id="pfLabel">REALTIME</span></div>
    <div class="card-body"><span class="value" id="power">0</span><span class="unit">W</span></div>
  </div>
  <div class="card card-energy">
    <div class="card-label"><span>ENERGI TERPAKAI</span><span class="card-sub">KUMULATIF</span></div>
    <div class="card-body"><span class="value" id="energy">0.000</span><span class="unit">kWh</span></div>
  </div>
</div>

<div class="panel">
  <div class="panel-title">KAPASITAS ENERGI</div>
  <div style="font-size: 12px; display:flex; justify-content:space-between;">
    <span>Penggunaan: <strong id="capacity">0.0%</strong></span>
    <span>Limit: <strong id="limitLabel">0.500 kWh</strong></span>
  </div>
  <div class="bar"><div class="fill" id="mainFill" style="width: 0%;"></div></div>
  <div class="cost-box">
    <span style="color:#94a3b8;">Estimasi Biaya Target Limit:</span>
    <span class="cost-val" id="costText">Rp 0</span>
  </div>
</div>

<div class="panel">
  <div class="panel-title">PENGATURAN TAMBAHAN BATAS ENERGI</div>
  <div class="form-group">
    <label>Token Akses</label>
    <input type="password" id="tokenInput" placeholder="Masukkan token...">
  </div>
  <div class="form-group">
    <label>Pilihan Cepat Tambahan (Preset Akumulasi)</label>
    <div class="chips-group">
      <button class="chip" onclick="tambahPreset(5, 'Wh')">+5 Wh</button>
      <button class="chip" onclick="tambahPreset(10, 'Wh')">+10 Wh</button>
      <button class="chip" onclick="tambahPreset(50, 'Wh')">+50 Wh</button>
      <button class="chip" onclick="tambahPreset(100, 'Wh')">+100 Wh</button>
    </div>
  </div>
  <div class="form-group">
    <label>Nilai & Satuan Tambahan Manual</label>
    <div class="row-flex">
      <input type="number" id="limitValueInput" step="any" value="0">
      <select id="unitSelect" style="width: 100px;">
        <option value="kWh">kWh</option>
        <option value="Wh" selected>Wh</option>
      </select>
    </div>
  </div>
  <button class="btn-primary" onclick="kirimTambahLimit()">TAMBAH BATAS ENERGI</button>
  <div class="note" id="configMsg" style="margin-top:8px;"></div>
</div>

<div class="panel">
  <div class="panel-title">TELEGRAM BOT</div>
  <div class="note" id="tgStatus" style="margin-bottom:10px;">Memuat status...</div>
  <div class="form-group">
    <label>Token Bot (dari @BotFather) - kosongkan jika tidak diubah</label>
    <input type="password" id="tgBot" placeholder="123456789:AAxxxxxxxx..." autocomplete="off">
  </div>
  <div class="form-group">
    <label>Chat ID</label>
    <div class="row-flex">
      <input type="text" id="tgChat" placeholder="contoh: 8012345678" inputmode="numeric">
      <button class="chip" style="white-space:nowrap" onclick="tgDetect()">DETEKSI</button>
    </div>
  </div>
  <div class="row-flex">
    <button class="btn-primary" onclick="tgSave()">SIMPAN</button>
    <button class="btn-primary" style="background:#1e293b" onclick="tgTest()">KIRIM TES</button>
  </div>
  <div class="note" id="tgMsg" style="margin-top:8px;">Pakai kolom "Token Akses" di atas untuk otorisasi. Untuk DETEKSI: kirim /start ke bot dulu.</div>
</div>

<div class="panel">
  <div class="panel-title">PROTECTION & RELAY STATUS</div>
  <div class="relay-status" id="relayStatus">STATUS: NORMAL</div>
  <button class="btn-primary" id="resetBtn" onclick="resetRelay()" disabled style="background:#1e293b; color:#64748b;">RESET TRIP</button>
  <div class="note" id="message" style="margin-top:10px">Monitoring energi aktif.</div>
</div>
</div>

<script>
const TARIF_PLN = 1444;

function hitungEstimasiHargaTarget() {
  const rawValue = parseFloat(document.getElementById('limitValueInput').value) || 0;
  const unit = document.getElementById('unitSelect').value;
  let targetKWh = (unit === 'Wh') ? rawValue / 1000.0 : rawValue;
  let currentLimitKWh = parseFloat(document.getElementById('limitLabel').textContent) || 0.500;
  let totalBiayaTarget = (currentLimitKWh + targetKWh) * TARIF_PLN;
  document.getElementById('costText').textContent = 'Rp ' + Math.round(totalBiayaTarget).toLocaleString('id-ID');
}

document.getElementById('limitValueInput').addEventListener('input', hitungEstimasiHargaTarget);
document.getElementById('unitSelect').addEventListener('change', hitungEstimasiHargaTarget);

function tambahPreset(val, unitTarget) {
  const inputField = document.getElementById('limitValueInput');
  document.getElementById('unitSelect').value = unitTarget;
  inputField.value = (parseFloat(inputField.value) || 0) + val;
  hitungEstimasiHargaTarget();
}

async function updateData() {
  try {
    const response = await fetch('/data?t=' + Date.now(), { cache: 'no-store' });
    if (!response.ok) throw new Error('HTTP ' + response.status);
    const data = await response.json();

    document.getElementById('current').textContent = Number(data.current).toFixed(2);
    document.getElementById('voltage').textContent = Number(data.voltage).toFixed(1);
    document.getElementById('power').textContent = Number(data.power).toFixed(0);
    document.getElementById('energy').textContent = Number(data.energy).toFixed(3);
    document.getElementById('pfLabel').textContent = 'PF ' + Number(data.pf).toFixed(2);
    document.getElementById('limitLabel').textContent = Number(data.limit).toFixed(3) + ' kWh';

    const percent = Math.min(100, Math.max(0, (Number(data.energy) / Number(data.limit)) * 100));
    document.getElementById('capacity').textContent = percent.toFixed(1) + '%';
    document.getElementById('mainFill').style.width = percent + '%';

    hitungEstimasiHargaTarget();

    const status = document.getElementById('relayStatus');
    const resetBtn = document.getElementById('resetBtn');
    const systemStatus = document.getElementById('systemStatus');
    const message = document.getElementById('message');

    if (data.tripped) {
      status.textContent = 'STATUS: ENERGY LIMIT TRIPPED';
      status.style.color = '#f87171';
      resetBtn.disabled = false;
      resetBtn.style.background = '#2563eb';
      resetBtn.style.color = '#ffffff';
      systemStatus.innerHTML = '<span class="dot" style="background:#f87171; box-shadow:0 0 8px #f87171;"></span> PROTECTION TRIPPED';
      message.textContent = 'Batas energi tercapai. Tambah limit sebelum reset.';
    } else {
      status.textContent = 'STATUS: NORMAL';
      status.style.color = '#34d399';
      resetBtn.disabled = true;
      resetBtn.style.background = '#1e293b';
      resetBtn.style.color = '#64748b';
      systemStatus.innerHTML = '<span class="dot"></span> SYSTEM ONLINE';
      message.textContent = 'Monitoring energi aktif.';
    }
  } catch (error) {
    document.getElementById('systemStatus').innerHTML = '<span class="dot" style="background:#ef4444; box-shadow:0 0 8px #ef4444;"></span> CONNECTION LOST';
  }
}

async function kirimTambahLimit() {
  const token = document.getElementById('tokenInput').value;
  const rawValue = parseFloat(document.getElementById('limitValueInput').value);
  const unit = document.getElementById('unitSelect').value;
  const msg = document.getElementById('configMsg');

  if (isNaN(rawValue) || rawValue <= 0) {
    msg.style.color = '#f87171';
    msg.textContent = 'Nilai tambahan harus valid (> 0)!';
    return;
  }

  let tambahanKWh = (unit === 'Wh') ? rawValue / 1000.0 : rawValue;

  try {
    const response = await fetch('/addlimit', {
      method: 'POST',
      headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
      body: 'token=' + encodeURIComponent(token) + '&add=' + tambahanKWh
    });
    const result = await response.text();
    if (response.ok) {
      msg.style.color = '#34d399';
      msg.textContent = 'SUKSES: ' + result;
      document.getElementById('limitValueInput').value = '0';
      updateData();
    } else {
      msg.style.color = '#f87171';
      msg.textContent = 'GAGAL: ' + result;
    }
  } catch (error) {
    msg.style.color = '#f87171';
    msg.textContent = 'Koneksi gagal ke server.';
  }
}

async function resetRelay() {
  try {
    const response = await fetch('/reset', { method: 'POST', cache: 'no-store' });
    document.getElementById('message').textContent = await response.text();
    updateData();
  } catch (error) {
    document.getElementById('message').textContent = 'Reset gagal.';
  }
}

async function loadTgInfo() {
  try {
    const d = await (await fetch('/telegram', { cache: 'no-store' })).json();
    const el = document.getElementById('tgStatus');
    el.style.color = d.configured ? '#34d399' : '#fbbf24';
    el.textContent = d.configured ? 'Terkonfigurasi (token ' + d.tokenHint + ')' : 'Belum dikonfigurasi - notifikasi Telegram nonaktif.';
  } catch (e) {}
}

async function tgPost(url, extra) {
  const msg = document.getElementById('tgMsg');
  const token = document.getElementById('tokenInput').value;
  msg.style.color = '#94a3b8';
  msg.textContent = 'Memproses...';
  try {
    const r = await fetch(url, {
      method: 'POST',
      headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
      body: 'token=' + encodeURIComponent(token) + (extra || '')
    });
    msg.style.color = r.ok ? '#34d399' : '#f87171';
    msg.textContent = await r.text();
    if (r.ok && url === '/telegram') document.getElementById('tgBot').value = '';
    loadTgInfo();
  } catch (e) {
    msg.style.color = '#f87171';
    msg.textContent = 'Koneksi gagal ke server.';
  }
}

function tgSave() {
  tgPost('/telegram', '&bot=' + encodeURIComponent(document.getElementById('tgBot').value) +
                      '&chat=' + encodeURIComponent(document.getElementById('tgChat').value));
}
function tgTest() { tgPost('/telegramtest'); }
function tgDetect() { tgPost('/telegramdetect'); }

loadTgInfo();

updateData();
setInterval(updateData, 1000);
</script>
</body>
</html>
)rawliteral";
