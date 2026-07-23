#ifndef HTML_H
#define HTML_H

String buildHtmlPage() {
  String html = R"HTML(
<!DOCTYPE html>
<html lang="pt-br">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Controle - Bomba e Peltier</title>
<style>
  body { font-family: Arial, sans-serif; background:#f2f4f7; margin:0; padding:20px; color:#222; }
  .card { background:#fff; border-radius:10px; padding:18px 20px; margin-bottom:16px; box-shadow:0 1px 4px rgba(0,0,0,0.1); max-width:480px; }
  h1 { font-size:20px; margin-bottom:16px; }
  h2 { font-size:16px; margin:0 0 10px 0; }
  .row { display:flex; justify-content:space-between; align-items:center; margin:8px 0; }
  .label { font-weight:bold; }
  .status-on { color:#1a8f3c; font-weight:bold; }
  .status-off { color:#a11; font-weight:bold; }
  .switch { position:relative; display:inline-block; width:54px; height:28px; }
  .switch input { display:none; }
  .slider { position:absolute; cursor:pointer; top:0; left:0; right:0; bottom:0; background:#ccc; transition:.3s; border-radius:28px; }
  .slider:before { position:absolute; content:""; height:22px; width:22px; left:3px; bottom:3px; background:white; transition:.3s; border-radius:50%; }
  input:checked + .slider { background:#2e7dff; }
  input:checked + .slider:before { transform:translateX(26px); }
  button { padding:10px 16px; border:none; border-radius:6px; font-size:14px; cursor:pointer; color:#fff; margin-right:8px; }
  .btn-on { background:#1a8f3c; }
  .btn-off { background:#a11; }
  input[type=number] { width:80px; padding:6px; border:1px solid #ccc; border-radius:6px; }
  .th-row { display:flex; justify-content:space-between; align-items:center; margin:6px 0; }
  .save-btn { background:#2e7dff; margin-top:10px; }
</style>
</head>
<body>

<h1>Sistema de Monitoramento e Controle</h1>

<div class="card">
  <h2>Leituras</h2>
  <div class="row"><span class="label">Temperatura:</span> <span id="temp">--</span> &deg;C</div>
  <div class="row"><span class="label">Turbidez (tensão):</span> <span id="turb">--</span> V</div>
</div>

<div class="card">
  <h2>Estados</h2>
  <div class="row"><span class="label">Bomba d'água:</span> <span id="pumpStatus">--</span></div>
  <div class="row"><span class="label">Pastilha Peltier:</span> <span id="peltierStatus">--</span></div>
</div>

<div class="card">
  <h2>Modo de Operação</h2>
  <div class="row">
    <span>Manual</span>
    <label class="switch">
      <input type="checkbox" id="modeToggle" onchange="toggleMode()">
      <span class="slider"></span>
    </label>
    <span>Automático</span>
  </div>
</div>

<div class="card" id="manualCard" style="display:none;">
  <h2>Controle Manual</h2>
  <div class="row">
    <span class="label">Bomba:</span>
    <div>
      <button class="btn-on" onclick="setPump('on')">Ligar</button>
      <button class="btn-off" onclick="setPump('off')">Desligar</button>
    </div>
  </div>
  <div class="row">
    <span class="label">Peltier:</span>
    <div>
      <button class="btn-on" onclick="setPeltier('on')">Ligar</button>
      <button class="btn-off" onclick="setPeltier('off')">Desligar</button>
    </div>
  </div>
</div>

<div class="card" id="autoCard" style="display:none;">
  <h2>Thresholds - Modo Automático</h2>
  <div class="th-row"><span>Peltier LIGA se Temp &ge;</span><input type="number" step="0.1" id="tempOn"> &deg;C</div>
  <div class="th-row"><span>Peltier DESLIGA se Temp &le;</span><input type="number" step="0.1" id="tempOff"> &deg;C</div>
  <div class="th-row"><span>Bomba LIGA se Turbidez(V) &le;</span><input type="number" step="0.01" id="turbOn"> V</div>
  <div class="th-row"><span>Bomba DESLIGA se Turbidez(V) &ge;</span><input type="number" step="0.01" id="turbOff"> V</div>
  <button class="save-btn" onclick="saveThresholds()">Salvar Thresholds</button>
</div>

<script>
function refreshData() {
  fetch('/data').then(r => r.json()).then(d => {
    document.getElementById('temp').innerText = d.temp.toFixed(2);
    document.getElementById('turb').innerText = d.turbidityVoltage.toFixed(2);

    document.getElementById('pumpStatus').innerText = d.pump ? 'LIGADA' : 'DESLIGADA';
    document.getElementById('pumpStatus').className = d.pump ? 'status-on' : 'status-off';

    document.getElementById('peltierStatus').innerText = d.peltier ? 'LIGADA' : 'DESLIGADA';
    document.getElementById('peltierStatus').className = d.peltier ? 'status-on' : 'status-off';

    document.getElementById('modeToggle').checked = d.autoMode;
    document.getElementById('manualCard').style.display = d.autoMode ? 'none' : 'block';
    document.getElementById('autoCard').style.display = d.autoMode ? 'block' : 'none';

    document.getElementById('tempOn').value = d.tempOn;
    document.getElementById('tempOff').value = d.tempOff;
    document.getElementById('turbOn').value = d.turbOn;
    document.getElementById('turbOff').value = d.turbOff;
  });
}

function toggleMode() {
  const isAuto = document.getElementById('modeToggle').checked;
  fetch('/setMode?mode=' + (isAuto ? 'auto' : 'manual')).then(refreshData);
}

function setPump(state) {
  fetch('/pump?state=' + state).then(refreshData);
}

function setPeltier(state) {
  fetch('/peltier?state=' + state).then(refreshData);
}

function saveThresholds() {
  const tempOn = document.getElementById('tempOn').value;
  const tempOff = document.getElementById('tempOff').value;
  const turbOn = document.getElementById('turbOn').value;
  const turbOff = document.getElementById('turbOff').value;
  fetch(`/setThresholds?tempOn=${tempOn}&tempOff=${tempOff}&turbOn=${turbOn}&turbOff=${turbOff}`)
    .then(refreshData);
}

setInterval(refreshData, 2000);
window.onload = refreshData;
</script>

</body>
</html>
)HTML";
  return html;
}

#endif