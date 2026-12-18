// Pagina de control servida por el NodeMCU en http://192.168.4.1
// Generado a partir de Web/interfaz_robot.html: si cambias la pagina, vuelve a copiarla aqui.
#pragma once
#include <pgmspace.h>
const char INTERFAZ_HTML[] PROGMEM = R"HTML(<!doctype html>
<html lang="es">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Control manipulador 4GDL</title>
<style>
:root{
  --bg:#f3f4f0; --panel:#fff; --fg:#1b201c; --muted:#5d665f; --line:#d5dad3;
  --accent:#1f6b4a; --accent-fg:#fff; --danger:#c62f2a; --warn:#a86a00;
  --arm:#1f6b4a; --ghost:#9aa59d; --grid:#e4e8e2;
  --sans:system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;
  --mono:ui-monospace,"Cascadia Mono",Consolas,Menlo,monospace;
}
@media (prefers-color-scheme:dark){:root{
  --bg:#111513; --panel:#1a201c; --fg:#e6ebe6; --muted:#9aa59d; --line:#2f3832;
  --accent:#5cc497; --accent-fg:#0d1a13; --danger:#ff6159; --warn:#e0b14a;
  --arm:#5cc497; --ghost:#55605a; --grid:#232a25; color-scheme:dark}}
*{box-sizing:border-box}
body{margin:0;background:var(--bg);color:var(--fg);font-family:var(--sans);font-size:14px;line-height:1.45}
header{display:flex;flex-wrap:wrap;align-items:center;gap:10px 16px;padding:12px 16px;border-bottom:1px solid var(--line);background:var(--panel);position:sticky;top:0;z-index:5}
h1{font-size:1.05rem;margin:0;font-weight:600;margin-right:auto}
h2{font-size:.75rem;letter-spacing:.07em;text-transform:uppercase;color:var(--accent);margin:0 0 10px;font-weight:600}
.pill{font-family:var(--mono);font-size:.8rem;padding:3px 10px;border-radius:99px;border:1px solid var(--line);color:var(--muted);white-space:nowrap}
.pill.on{border-color:var(--accent);color:var(--accent)}
.pill.err{border-color:var(--danger);color:var(--danger)}
button{font:inherit;padding:7px 12px;border-radius:7px;border:1px solid var(--line);background:var(--bg);color:var(--fg);cursor:pointer;white-space:nowrap}
button:hover{border-color:var(--muted)}
button.pri{background:var(--accent);border-color:var(--accent);color:var(--accent-fg);font-weight:600}
button.stop{background:var(--danger);border-color:var(--danger);color:#fff;font-weight:700;letter-spacing:.04em}
button:disabled{opacity:.45;cursor:default}
button.sm{padding:3px 8px;font-size:.8rem}
main{display:grid;grid-template-columns:minmax(300px,360px) minmax(0,1fr) minmax(300px,380px);gap:14px;padding:14px 16px;max-width:1500px;margin:0 auto}
@media (max-width:1150px){main{grid-template-columns:minmax(0,1fr) minmax(0,1fr)} .view{grid-column:1/-1;order:-1}}
@media (max-width:720px){main{grid-template-columns:minmax(0,1fr)}}
.card{background:var(--panel);border:1px solid var(--line);border-radius:10px;padding:14px 16px;min-width:0}
.col{display:flex;flex-direction:column;gap:14px;min-width:0}
.joint{display:grid;grid-template-columns:54px 1fr 76px;gap:4px 10px;align-items:center;padding:8px 0;border-top:1px solid var(--line)}
.joint:first-of-type{border-top:none}
.joint b{font-size:.9rem}
.joint small{grid-column:1/-1;color:var(--muted);font-family:var(--mono);font-size:.75rem;display:flex;justify-content:space-between}
input[type=range]{width:100%;accent-color:var(--accent)}
input[type=number],input[type=text]{font:inherit;font-family:var(--mono);width:100%;padding:5px 6px;border-radius:6px;border:1px solid var(--line);background:var(--bg);color:var(--fg);min-width:0}
.row{display:flex;gap:8px;flex-wrap:wrap;align-items:center}
.actions{display:grid;grid-template-columns:1fr 1fr;gap:8px;margin-top:12px}
.actions .stop{grid-column:1/-1;padding:12px}
.views{display:grid;grid-template-columns:3fr 2fr;gap:10px}
@media (max-width:720px){.views{grid-template-columns:1fr}}
svg{width:100%;height:auto;display:block;background:var(--bg);border-radius:8px;border:1px solid var(--line)}
svg text{font-family:var(--mono);fill:var(--muted)}
#side text{font-size:17px} #top text{font-size:28px}
.readout{display:grid;grid-template-columns:repeat(3,1fr);gap:8px;margin-top:10px;font-family:var(--mono)}
.readout div{background:var(--bg);border:1px solid var(--line);border-radius:7px;padding:6px 8px}
.readout span{display:block;font-size:.7rem;color:var(--muted)}
.ik{display:grid;grid-template-columns:repeat(4,1fr);gap:8px}
.ik label{font-size:.75rem;color:var(--muted);display:flex;flex-direction:column;gap:3px}
.msg{font-size:.85rem;color:var(--muted);margin:8px 0 0;min-height:1.3em}
.msg.bad{color:var(--danger)}
.seq{list-style:none;margin:10px 0 0;padding:0;max-height:320px;overflow:auto;border:1px solid var(--line);border-radius:8px}
.seq li{display:grid;grid-template-columns:24px 1fr auto;gap:8px;align-items:center;padding:6px 8px;border-top:1px solid var(--line);font-family:var(--mono);font-size:.78rem}
.seq li:first-child{border-top:none}
.seq li.now{background:color-mix(in srgb,var(--accent) 15%,transparent)}
.seq li .n{color:var(--muted)}
.seq li .v{overflow:hidden;text-overflow:ellipsis;white-space:nowrap}
.seq li .b{display:flex;gap:4px;align-items:center}
.seq li input{width:62px;padding:2px 4px}
.seq .empty{display:block;color:var(--muted);font-family:var(--sans);padding:14px;text-align:center}
.log{font-family:var(--mono);font-size:.75rem;height:180px;overflow:auto;background:var(--bg);border:1px solid var(--line);border-radius:8px;padding:6px 8px;white-space:pre-wrap;word-break:break-all}
.log .tx{color:var(--accent)} .log .info{color:var(--muted)} .log .err{color:var(--danger)}
.hint{color:var(--muted);font-size:.8rem;margin:8px 0 0}
.pidk{display:grid;grid-template-columns:repeat(3,1fr) auto;gap:8px;align-items:end}
.pidk label{font-size:.75rem;color:var(--muted);display:flex;flex-direction:column;gap:3px}
#graf{width:100%;height:190px;display:block;background:var(--bg);border:1px solid var(--line);border-radius:8px;margin-top:10px}
.leyenda{display:flex;flex-wrap:wrap;gap:12px;font-size:.75rem;color:var(--muted);margin-top:6px;font-family:var(--mono)}
.leyenda i{display:inline-block;width:16px;height:3px;border-radius:2px;vertical-align:middle;margin-right:5px}
table.res{width:100%;border-collapse:collapse;font-family:var(--mono);font-size:.72rem;margin-top:10px}
table.res th,table.res td{padding:4px 5px;border-top:1px solid var(--line);text-align:right;white-space:nowrap}
table.res th{color:var(--muted);font-weight:500}
table.res td:first-child,table.res th:first-child{text-align:left}
.tablaRes{overflow-x:auto}
kbd{font-family:var(--mono);font-size:.75rem;border:1px solid var(--line);border-radius:4px;padding:0 4px}
</style>
</head>
<body>
<header>
  <h1>Control del manipulador 4 GDL</h1>
  <span id="estado" class="pill">Simulación</span>
  <button id="btnUsb" class="pri">Conectar por USB</button>
  <button id="btnDesc" disabled>Desconectar</button>
</header>

<main>
  <!-- Columna 1: articulaciones -->
  <div class="col">
    <section class="card">
      <h2>Articulaciones</h2>
      <div id="joints"></div>
      <div class="joint" style="border-top:1px solid var(--line)">
        <b>Veloc.</b><input id="vel" type="range" min="10" max="100" step="5" value="60"><input id="velN" type="number" min="10" max="100" step="5" value="60">
        <small><span>lento</span><span>% de la velocidad máxima</span><span>rápido</span></small>
      </div>
      <div class="actions">
        <button id="btnStop" class="stop" title="Esc">PARAR <kbd style="color:#fff;border-color:#fff8">Esc</kbd></button>
        <button id="btnHome">Pose de inicio</button>
        <button id="btnSoltar" title="Quita la fuerza a todos los motores">Soltar motores</button>
        <button id="btnAbrir">Abrir pinza</button>
        <button id="btnCerrar">Cerrar pinza</button>
      </div>
      <p class="hint">Los ángulos son grados desde la pose de inicio. Si una articulación gira al revés que la vista, cambia su <code>invertir</code> en el firmware.</p>
    </section>
  </div>

  <!-- Columna 2: vista -->
  <div class="col view">
    <section class="card">
      <h2>Vista del brazo</h2>
      <div class="views">
        <svg id="side" viewBox="-160 -470 620 500" aria-label="Vista lateral"></svg>
        <svg id="top" viewBox="-420 -420 840 840" aria-label="Vista desde arriba"></svg>
      </div>
      <div class="readout">
        <div><span>X (mm)</span><b id="rx">0</b></div>
        <div><span>Y (mm)</span><b id="ry">0</b></div>
        <div><span>Z (mm)</span><b id="rz">0</b></div>
      </div>
      <div class="row" style="margin-top:8px"><button id="btnEspejo" class="sm" title="Si la vista lateral se ve como en un espejo respecto al robot, púlsalo">⇄ Voltear vista lateral</button></div>
      <p class="hint">Línea sólida: dónde está el robot. Punteada: a dónde va. Haz clic en la vista lateral para mandar la punta de la pinza a ese punto (misma base e inclinación).</p>
    </section>
    <section class="card">
      <h2>Consola</h2>
      <div id="log" class="log"></div>
      <div class="row" style="margin-top:8px">
        <input id="cmd" type="text" placeholder="Orden manual, ej. J2 30  ·  M 0 20 -30 10 50  ·  A (ayuda)" style="flex:1">
        <button id="btnEnviar">Enviar</button>
      </div>
    </section>
  </div>

  <!-- Columna 3: punto y secuencia -->
  <div class="col">
    <section class="card">
      <h2>Ir a un punto (cinemática inversa)</h2>
      <div class="ik">
        <label>X mm<input id="ikx" type="number" step="5" value="130"></label>
        <label>Y mm<input id="iky" type="number" step="5" value="90"></label>
        <label>Z mm<input id="ikz" type="number" step="5" value="128"></label>
        <label>Inclin. °<input id="ikp" type="number" step="5" value="-90"></label>
      </div>
      <div class="row" style="margin-top:10px">
        <button id="btnIk" class="pri">Calcular e ir</button>
        <button id="btnIkAct">Usar punto actual</button>
      </div>
      <p id="ikMsg" class="msg">Coordenadas de la punta de la pinza, desde el centro de la base al nivel de la mesa. Inclinación −90° = pinza apuntando hacia abajo.</p>
    </section>
    <section class="card">
      <h2>Control PID del hombro (J2)</h2>
      <div class="row">
        <label class="row" style="gap:6px;font-weight:600"><input id="pidOn" type="checkbox"> Activar PID</label>
        <span id="pidEstado" class="pill">apagado</span>
      </div>
      <div class="pidk" style="margin-top:10px">
        <label>Kp<input id="kp" type="number" step="0.1" min="0" value="0.5"></label>
        <label>Ki<input id="ki" type="number" step="0.1" min="0" value="2"></label>
        <label>Kd<input id="kd" type="number" step="0.01" min="0" value="0.02"></label>
        <button id="btnK">Aplicar</button>
      </div>
      <canvas id="graf" aria-label="Gráfica de referencia y medida de J2"></canvas>
      <div class="leyenda"><span><i style="background:var(--ghost)"></i>referencia</span><span><i style="background:var(--accent)"></i>medida (sensor)</span><span><i style="background:var(--warn)"></i>corrección del PID (°)</span></div>
      <div class="row" style="margin-top:10px">
        <button id="btnEscalon" class="pri">Prueba de escalón (±20°)</button>
        <button id="btnLeer" class="sm">Leer sensor (L)</button>
        <button id="btnCsv" class="sm" disabled>CSV de la última prueba</button>
      </div>
      <div class="tablaRes"><table class="res" id="tablaRes" hidden>
        <thead><tr><th>Prueba</th><th>Kp</th><th>Ki</th><th>Kd</th><th>t sub. (s)</th><th>Sobreimp. %</th><th>t est. (s)</th><th>Error final °</th></tr></thead><tbody></tbody></table></div>
      <label class="row hint" style="gap:6px"><input id="soporte" type="checkbox"> Tengo montado el soporte del potenciómetro (evita que el brazo choque con él)</label>
      <p id="pidMsg" class="hint">Sin el robot, la gráfica usa un modelo simulado del hombro que cede por su peso. Prueba el escalón con el PID apagado y luego encendido, y compara el error final.</p>
    </section>
    <section class="card">
      <h2>Secuencia (enseñar y repetir)</h2>
      <div class="row">
        <button id="btnGuardar" class="pri">+ Guardar pose</button>
        <button id="btnPlay">▶ Reproducir</button>
        <button id="btnPlayStop" disabled>■ Detener</button>
        <label class="row" style="gap:4px"><input id="loop" type="checkbox"> repetir</label>
      </div>
      <ul id="seq" class="seq"></ul>
      <div class="row" style="margin-top:8px">
        <button id="btnExp" class="sm">Exportar .json</button>
        <button id="btnImp" class="sm">Importar</button>
        <button id="btnBorrar" class="sm">Borrar todo</button>
        <input id="fileImp" type="file" accept=".json,application/json" hidden>
      </div>
      <p class="hint">Mueve el brazo a cada posición y pulsa <b>Guardar pose</b>. La columna de la derecha es la pausa en ms después de llegar. La secuencia se guarda en este navegador.</p>
    </section>
  </div>
</main>

<script>
"use strict";
// ---------------- Geometría (mm) y pose de inicio: tabla DH: ver Docs/poster_A0.pdf ----------------
// i  θi          di    ai   αi
// 1  q1 + 0°     100   0    90°
// 2  q2 + 90°    0     150  0
// 3  q3 − 90°    0     130  0
// 4  q4 − 90°    −90   122  0     (d4: la pinza está corrida 90 mm hacia un costado del brazo)
const D1 = 100, A2 = 150, A3 = 130, A4 = 122, D4 = -90;
const E = -D4;                                   // desplazamiento lateral de la pinza
const HOME = [0, 90, -90, -90];                 // θ1..θ4 DH en la pose de inicio
const LIM = [[-90, 90], [-90, 90], [-90, 90], [-90, 90], [0, 100]];
const VEL = [55, 60, 70, 90, 150];             // igual que el firmware
const NOMBRES = [["J1", "Base"], ["J2", "Hombro"], ["J3", "Codo"], ["J4", "Muñeca"], ["Pinza", "% cerrada"]];
const rad = d => d * Math.PI / 180, deg = r => r * 180 / Math.PI;
const $ = id => document.getElementById(id);

// Cinemática directa: q (grados desde inicio) -> puntos en el plano del brazo (r, z) y XYZ de la punta
function fk(dl) {
  const t = HOME.map((h, i) => rad(h + dl[i]));
  const s2 = t[1], s3 = t[1] + t[2], s4 = s3 + t[3];
  const p0 = [0, 0], p1 = [0, D1];
  const p2 = [p1[0] + A2 * Math.cos(s2), p1[1] + A2 * Math.sin(s2)];
  const p3 = [p2[0] + A3 * Math.cos(s3), p2[1] + A3 * Math.sin(s3)];
  const p4 = [p3[0] + A4 * Math.cos(s4), p3[1] + A4 * Math.sin(s4)];
  const c1 = Math.cos(t[0]), sn1 = Math.sin(t[0]);
  return { pts: [p0, p1, p2, p3, p4], s4, th1: t[0],
           xyz: [p4[0] * c1 - E * sn1, p4[0] * sn1 + E * c1, p4[1]] };
}
// Zona prohibida: con el potenciómetro montado en el hombro, el antebrazo y la mano
// no pueden bajar junto al hombro (igual que chocaSoporte() del firmware)
let soportePot = true;
try { soportePot = localStorage.getItem("robot4gdl_soporte") !== "0"; } catch {}
function choca(dl) {
  if (!soportePot) return false;
  const t2 = rad(90 + dl[1]), t3 = t2 + rad(-90 + dl[2]), t4 = t3 + rad(-90 + dl[3]);
  const ex = A2 * Math.cos(t2), ez = D1 + A2 * Math.sin(t2), wx = ex + A3 * Math.cos(t3), wz = ez + A3 * Math.sin(t3);
  const px = wx + A4 * Math.cos(t4), pz = wz + A4 * Math.sin(t4);
  for (let k = 0; k <= 20; k++) { const f = k / 20;
    const ax = ex + (wx - ex) * f, az = ez + (wz - ez) * f, bx = wx + (px - wx) * f, bz = wz + (pz - wz) * f;
    if ((Math.abs(ax) < 26 && az < 125) || (Math.abs(bx) < 26 && bz < 125)) return true; }
  return false;
}
// Cinemática inversa: punta (x, y, z) + inclinación -> q de J1..J4, o un error explicado
function ik(x, y, z, pitch, actual) {
  actual = actual || cmd;
  const rho2 = x * x + y * y;
  if (rho2 < E * E - 1e-6) return { err: "Fuera de alcance: el punto está a menos de " + E + " mm del eje de la base (la pinza va corrida " + E + " mm hacia el costado)." };
  const rr = Math.sqrt(Math.max(0, rho2 - E * E));
  const phi = rad(pitch);
  const opciones = [];
  let alcanza = false, chocaAlguna = false;
  for (const r of rr < 1e-6 ? [0] : [rr, -rr]) {          // brazo hacia adelante o hacia atrás
    const th1 = Math.atan2(y, x) - Math.atan2(E, r);
    const rw = r - A4 * Math.cos(phi), zw = z - D1 - A4 * Math.sin(phi);   // centro de la muñeca
    const c3 = (rw * rw + zw * zw - A2 * A2 - A3 * A3) / (2 * A2 * A3);
    if (c3 > 1 + 1e-9 || c3 < -1 - 1e-9) continue;
    alcanza = true;
    for (const sg of [-1, 1]) {                            // codo arriba o codo abajo
      const t3 = sg * Math.acos(Math.max(-1, Math.min(1, c3)));
      const t2 = Math.atan2(zw, rw) - Math.atan2(A3 * Math.sin(t3), A2 + A3 * Math.cos(t3));
      const t4 = phi - t2 - t3;
      const d = [th1, t2, t3, t4].map(deg).map((v, i) => { let a = v - HOME[i]; while (a > 180) a -= 360; while (a < -180) a += 360; return a; });
      let ok = d.every((v, i) => v >= LIM[i][0] - 0.05 && v <= LIM[i][1] + 0.05);
      if (ok && choca(d)) { ok = false; chocaAlguna = true; }
      opciones.push({ d, ok, cost: d.reduce((s, v, i) => s + Math.abs(v - actual[i]), 0) });
    }
  }
  if (!alcanza) return { err: "Fuera de alcance: con esa inclinación de la pinza el punto queda demasiado lejos o demasiado cerca." };
  const val = opciones.filter(o => o.ok).sort((a, b) => a.cost - b.cost);
  if (!val.length && chocaAlguna) return { err: "Para llegar ahí el brazo chocaría con el soporte del potenciómetro del hombro. Prueba un punto más lejos de la base." };
  if (!val.length) return { err: "El brazo llega a esa distancia, pero alguna articulación tendría que pasar de ±90°. Prueba otra inclinación o un punto más cerca." };
  return { d: val[0].d.map(v => Math.round(v * 10) / 10) };
}

// ---------------- Estado ----------------
let cmd = [0, 0, 0, 0, 0];     // lo que pide la interfaz
let real = [0, 0, 0, 0, 0];    // lo que informa el robot
let moving = false, suelto = false, conn = null, objetivo = null;

// ---------------- Simulador (misma lógica que el firmware) ----------------
function Sim() {
  const pos = [0, 0, 0, 0, 0], dest = [0, 0, 0, 0, 0], v = [0, 0, 0, 0, 0], vL = VEL.slice(), aL = VEL.map(x => x * 3);
  let pct = 60, sue = false;
  // planta simulada del hombro: el servo sigue la orden con retardo y cede por el peso del brazo
  let s2 = 0, med2 = 0, medAnt = 0, dF = 0, integ = 0, corr2 = 0, pidS = false, K = [0.5, 2, 0.02], t0 = performance.now();
  function plantaPaso(dt) {
    const u = pos[1] + corr2;
    s2 += Math.max(-300 * dt, Math.min(300 * dt, (u - s2) * dt / 0.08));
    const f = fk([pos[0], s2, pos[2], pos[3], 0]);
    const ced = 0.035 * f.pts[4][0] + 1.0;                       // grados que cede según qué tan estirado está
    med2 += 0.4 * ((s2 - ced + (Math.random() - .5) * .3) - med2);
    const d = -(med2 - medAnt) / dt; medAnt = med2; dF += .3 * (d - dF);
    if (!pidS || sue) { corr2 = 0; integ = 0; return; }
    const e = pos[1] - med2, uu = K[0] * e + K[1] * integ + K[2] * dF;
    if (Math.abs(uu) < 15 || (uu > 0) !== (e > 0)) integ += e * dt;
    if (K[1] > 0) integ = Math.max(-15 / K[1], Math.min(15 / K[1], integ));
    corr2 = Math.max(-15, Math.min(15, K[0] * e + K[1] * integ + K[2] * dF));
  }
  function mover(nuevo, usar, coord) {
    const prueba = dest.map((v, i) => usar[i] ? Math.min(LIM[i][1], Math.max(LIM[i][0], nuevo[i])) : v);
    if (choca(prueba)) return "# ERR esa pose choca con el soporte del potenciometro; no se mueve";
    sue = false; const t = []; let tM = 0;
    for (let i = 0; i < 5; i++) if (usar[i]) {
      dest[i] = Math.min(LIM[i][1], Math.max(LIM[i][0], nuevo[i]));
      t[i] = Math.abs(dest[i] - pos[i]) / (VEL[i] * pct / 100); tM = Math.max(tM, t[i]);
    }
    for (let i = 0; i < 5; i++) if (usar[i]) {
      const vv = VEL[i] * pct / 100, k = coord && tM > 0 ? Math.max(t[i] / tM, .02) : 1;
      vL[i] = vv * k; aL[i] = vv * 3 * k;
    }
  }
  const yo = this;
  const reloj = setInterval(() => {
    if (conn !== yo) return;              // solo cuando la simulación es la conexión activa
    if (sue) return; const dt = .02;
    for (let i = 0; i < 5; i++) {
      const d = dest[i] - pos[i], dist = Math.abs(d);
      if (dist < .01 && Math.abs(v[i]) < .5) { pos[i] = dest[i]; v[i] = 0; continue; }
      const dir = Math.sign(d), vd = dir * Math.min(vL[i], Math.sqrt(2 * aL[i] * dist)), dv = aL[i] * dt;
      v[i] = v[i] < vd ? Math.min(v[i] + dv, vd) : Math.max(v[i] - dv, vd);
      pos[i] += v[i] * dt;
      if ((dest[i] - pos[i]) * dir <= 0) { pos[i] = dest[i]; v[i] = 0; }
    }
    plantaPaso(dt);
    recibir(estado(), true);
  }, 20);
  const estado = () => "E " + pos.map(p => p.toFixed(1)).join(" ") + " " +
    (pos.some((p, i) => Math.abs(dest[i] - p) > .01 || v[i]) ? 1 : 0) + " " + pct + " " + (sue ? 1 : 0) +
    " " + (pidS ? 1 : 0) + " " + med2.toFixed(1) + " - " + corr2.toFixed(1) + " 0 " + Math.round(performance.now() - t0);
  this.nombre = "Simulación"; this.sim = true;
  this.send = line => {
    const out = [];
    for (const parte of line.split(";")) {
      const c = parte.trim(); if (!c) continue;
      const k = c[0].toUpperCase(), nums = c.slice(k === "J" ? 2 : 1).split(/[\s,]+/).filter(Boolean).map(Number);
      const usar = [0, 0, 0, 0, 0], nv = [0, 0, 0, 0, 0];
      if (k === "J" && /[1-4]/.test(c[1]) && nums.length) { const i = +c[1] - 1; nv[i] = nums[0]; usar[i] = 1; { const m = mover(nv, usar, false); if (m) out.push(m); } }
      else if (k === "P" && nums.length) { nv[4] = nums[0]; usar[4] = 1; { const m = mover(nv, usar, false); if (m) out.push(m); } }
      else if (k === "M" && nums.length >= 4) { nums.slice(0, 5).forEach((n, i) => { nv[i] = n; usar[i] = 1; }); { const m = mover(nv, usar, true); if (m) out.push(m); } }
      else if (k === "X" && nums.length >= 3) { const r = ik(nums[0], nums[1], nums[2], nums.length > 3 ? nums[3] : -90, pos);
        if (r.err) out.push("# ERR " + r.err); else { out.push("# IK -> " + r.d.join(" ")); const m = mover([...r.d, 0], [1, 1, 1, 1, 0], true); if (m) out.push(m); } }
      else if (k === "V" && nums.length) pct = Math.min(100, Math.max(10, nums[0]));
      else if (k === "C" && nums.length) { pidS = nums[0] !== 0; integ = 0; corr2 = 0; out.push(pidS ? "# PID activado (simulado)" : "# PID apagado (simulado)"); }
      else if (k === "K" && nums.length >= 3) { K = nums.slice(0, 3).map(x => Math.max(0, x)); integ = 0; out.push("# Ganancias Kp=" + K[0] + " Ki=" + K[1] + " Kd=" + K[2]); }
      else if (k === "Q" && nums.length) { pos[1] = dest[1] = Math.min(90, Math.max(-90, nums[0])); v[1] = 0; sue = false; }
      else if (k === "L") out.push("# ADC J2=" + Math.round(300 + (med2 + 40) * 420 / 80) + " (simulado)");
      else if (k === "T") {}
      else if (k === "H") mover([0, 0, 0, 0, 0], [1, 1, 1, 1, 0], true);
      else if (k === "S") for (let i = 0; i < 5; i++) { dest[i] = pos[i]; v[i] = 0; }
      else if (k === "R") { for (let i = 0; i < 5; i++) { dest[i] = pos[i]; v[i] = 0; } sue = true; out.push("# Suelto (simulado)"); }
      else if (k === "Z") { pos[0] = dest[0] = 0; out.push("# Cero de la base fijado aqui"); }
      else if (k === "?") {}
      else if (k === "A") out.push("# J1..J4 <grados> | P <0-100> | M j1 j2 j3 j4 [p] | V <10-100>", "# H inicio | S parar | R soltar | Z cero base | ? estado");
      else out.push("# ERR no entiendo: " + c);
    }
    out.push(estado());
    out.forEach(l => recibir(l, true));
  };
  this.close = () => clearInterval(reloj);   // al conectar el robot, la simulación se detiene
}

// ---------------- USB (Web Serial) ----------------
async function conectarUsb() {
  if (!("serial" in navigator)) {
    log("Este navegador no tiene Web Serial. Abre esta página en Google Chrome o Microsoft Edge (Brave suele traerlo desactivado). También puedes usar el WiFi del robot.", "err");
    return;
  }
  let port;
  try { port = await navigator.serial.requestPort(); } catch { return; }
  try { await port.open({ baudRate: 115200 }); }
  catch (e) { log("No se pudo abrir el puerto: " + e.message + " (¿está abierto el Monitor Serie de Arduino? ciérralo)", "err"); return; }
  const enc = new TextEncoder(), writer = port.writable.getWriter();
  const reader = port.readable.pipeThrough(new TextDecoderStream()).getReader();
  let abierto = true, buf = "";
  const c = {
    nombre: "USB", sim: false,
    send: line => writer.write(enc.encode(line + "\n")).catch(() => {}),
    close: async () => { abierto = false; try { await reader.cancel(); } catch {} try { writer.releaseLock(); await port.close(); } catch {} }
  };
  (async () => {
    try {
      while (abierto) {
        const { value, done } = await reader.read(); if (done) break;
        buf += value; let i;
        while ((i = buf.search(/\r?\n/)) >= 0) { const l = buf.slice(0, i).trim(); buf = buf.slice(i + 1).replace(/^\n/, ""); if (l) recibir(l); }
      }
    } catch (e) { log("Se perdió la conexión USB: " + e.message, "err"); }
    if (conn === c) usarConexion(new Sim(), true);
  })();
  usarConexion(c);
  setTimeout(() => enviar("T 50", true), 1800);          // estado cada 50 ms para la gráfica del PID
  log("Conectado por USB. El NodeMCU se reinicia al conectar: los servos vuelven a la pose de inicio.", "info");
}

// ---------------- WiFi (cuando la página la sirve el propio NodeMCU) ----------------
function conexionWifi() {
  let ocupado = false;
  const c = { nombre: "WiFi", sim: false, close: () => {} };
  const cola = [];
  c.send = line => { cola.push(line); bombear(); };
  async function bombear() {
    if (ocupado || !cola.length) return;
    ocupado = true;
    const line = cola.splice(0, cola.length).join(";");   // junta lo pendiente en un solo pedido
    try {
      const r = await fetch("/c?q=" + encodeURIComponent(line), { cache: "no-store" });
      (await r.text()).split(/\r?\n/).forEach(l => l.trim() && recibir(l.trim()));
      marcarEstado("WiFi", "on");
    } catch { marcarEstado("WiFi sin respuesta", "err"); }
    ocupado = false; bombear();
  }
  return c;
}

// ---------------- Conexión común ----------------
let ultimoEnvio = 0, pendientes = {};
function usarConexion(c, silencio) {
  if (conn && conn !== c) conn.close();
  conn = c;
  marcarEstado(c.nombre, c.sim ? "" : "on");
  $("btnUsb").disabled = !c.sim; $("btnDesc").disabled = c.sim || c.nombre === "WiFi";
  primerEstado = true;
  if (!c.sim) setTimeout(() => enviar("?", true), 1500);
  if (!silencio && c.sim) log("Modo simulación.", "info");
}
function marcarEstado(t, cls) { const e = $("estado"); e.textContent = t; e.className = "pill " + (cls || ""); }
function enviar(line, mudo) {
  if (!conn) return;
  if (!mudo) log("> " + line, "tx");
  if (line !== "?") primerEstado = false;   // ya hay una orden: no pisar lo pedido con el primer estado
  conn.send(line); ultimoEnvio = performance.now();
}
// los sliders mandan como máximo ~16 órdenes por segundo
function pedir(i, v) { pendientes[i] = v; }
setInterval(() => {
  const ks = Object.keys(pendientes);
  if (ks.length) {
    const line = ks.map(i => i == 4 ? "P " + pendientes[i] : "J" + (+i + 1) + " " + pendientes[i]).join(";");
    pendientes = {}; enviar(line, true);
  } else if (performance.now() - ultimoEnvio > 200) enviar("?", true);
}, 60);

let primerEstado = true;
function recibir(l, deSim) {
  if (l.startsWith("E ")) {
    const p = l.split(/\s+/).slice(1).map(Number);
    if (p.length >= 5 && p.slice(0, 5).every(Number.isFinite)) {
      real = p.slice(0, 5); moving = p[5] === 1; suelto = p[7] === 1;
      if (p.length >= 14) datoPid(p);
      if (primerEstado) { primerEstado = false; cmd = real.slice(); syncSliders(); if (p[6]) { $("vel").value = $("velN").value = p[6]; } }
      dibujar();
    }
    return;
  }
  log(l, l.includes("ERR") ? "err" : "info");
}

// ---------------- Consola ----------------
function log(t, cls) {
  const el = $("log"), d = document.createElement("div");
  d.className = cls || ""; d.textContent = t; el.appendChild(d);
  while (el.childNodes.length > 300) el.removeChild(el.firstChild);
  el.scrollTop = el.scrollHeight;
}

// ---------------- Sliders ----------------
const jr = [], jn = [];
(function crearSliders() {
  const cont = $("joints");
  NOMBRES.forEach(([n, d], i) => {
    const w = document.createElement("div"); w.className = "joint";
    const step = i === 4 ? 5 : 1;
    w.innerHTML = `<b>${n}</b><input type="range" min="${LIM[i][0]}" max="${LIM[i][1]}" step="${step}" value="0" aria-label="${n} ${d}">
      <input type="number" min="${LIM[i][0]}" max="${LIM[i][1]}" step="${step}" value="0" aria-label="${n} valor">
      <small><span>${d}</span><span>real: <span id="real${i}">0.0</span>${i === 4 ? " %" : "°"}</span></small>`;
    cont.appendChild(w);
    const r = w.querySelector("input[type=range]"), num = w.querySelector("input[type=number]");
    jr.push(r); jn.push(num);
    const fijar = v => {
      const prueba = cmd.slice(); prueba[i] = v;
      if (choca(prueba)) { r.value = num.value = cmd[i]; avisoChoque(); return; }
      cmd[i] = v; r.value = num.value = v; pedir(i, v); dibujar();
    };
    r.addEventListener("input", () => fijar(+r.value));
    num.addEventListener("change", () => fijar(Math.min(LIM[i][1], Math.max(LIM[i][0], +num.value || 0))));
  });
})();
let tAviso = 0;
function avisoChoque() {
  const ahora = performance.now(); if (ahora - tAviso < 3000) return; tAviso = ahora;
  log("No se mueve más: el antebrazo o la mano chocarían con el soporte del potenciómetro.", "err");
}
function syncSliders() { cmd.forEach((v, i) => { jr[i].value = v; jn[i].value = Math.round(v * 10) / 10; }); }
function irA(d, p) {   // movimiento coordinado
  const pinza = p === undefined ? cmd[4] : p;
  cmd = [...d.slice(0, 4), pinza]; syncSliders(); pendientes = {};
  enviar("M " + cmd.map(v => +v.toFixed(1)).join(" ")); dibujar();
}

$("vel").addEventListener("input", e => { $("velN").value = e.target.value; enviar("V " + e.target.value, true); });
$("velN").addEventListener("change", e => { const v = Math.min(100, Math.max(10, +e.target.value || 60)); e.target.value = $("vel").value = v; enviar("V " + v); });
function stopTodo() { secuenciaActiva = false; pendientes = {}; enviar("S"); cmd = real.slice(); syncSliders(); dibujar(); actualizarSeq(); }
$("btnStop").onclick = stopTodo;
document.addEventListener("keydown", e => { if (e.key === "Escape") stopTodo(); });
$("btnHome").onclick = () => { cmd = [0, 0, 0, 0, cmd[4]]; syncSliders(); pendientes = {}; enviar("H"); dibujar(); };
$("btnSoltar").onclick = () => { secuenciaActiva = false; enviar("R"); };
$("btnAbrir").onclick = () => { cmd[4] = 0; syncSliders(); enviar("P 0"); };
$("btnCerrar").onclick = () => { cmd[4] = 100; syncSliders(); enviar("P 100"); };
$("btnUsb").onclick = conectarUsb;
$("btnDesc").onclick = () => { usarConexion(new Sim()); };
function enviarManual() { const t = $("cmd").value.trim(); if (!t) return; enviar(t); $("cmd").value = ""; }
$("btnEnviar").onclick = enviarManual;
$("cmd").addEventListener("keydown", e => { if (e.key === "Enter") enviarManual(); });

// ---------------- Cinemática inversa ----------------
function probarIk(x, y, z, p) {
  const r = ik(x, y, z, p), m = $("ikMsg");
  objetivo = r.err ? null : [x, y, z];
  if (r.err) { m.textContent = r.err; m.className = "msg bad"; return; }
  m.className = "msg";
  m.textContent = "J1 " + r.d[0] + "°  J2 " + r.d[1] + "°  J3 " + r.d[2] + "°  J4 " + r.d[3] + "°";
  irA(r.d);
}
$("btnIk").onclick = () => probarIk(+$("ikx").value, +$("iky").value, +$("ikz").value, +$("ikp").value);
$("btnIkAct").onclick = () => {
  const f = fk(cmd);
  $("ikx").value = f.xyz[0].toFixed(0); $("iky").value = f.xyz[1].toFixed(0); $("ikz").value = f.xyz[2].toFixed(0);
  $("ikp").value = Math.round(deg(f.s4));
};
$("side").addEventListener("click", e => {
  const svg = $("side"), pt = svg.createSVGPoint(); pt.x = e.clientX; pt.y = e.clientY;
  const q = pt.matrixTransform(svg.getScreenCTM().inverse());
  const r = espejo ? -q.x : q.x, z = -q.y, f = fk(cmd), t1 = f.th1, p = Math.round(deg(f.s4));
  const x = r * Math.cos(t1) - E * Math.sin(t1), y = r * Math.sin(t1) + E * Math.cos(t1);
  $("ikx").value = x.toFixed(0); $("iky").value = y.toFixed(0); $("ikz").value = z.toFixed(0); $("ikp").value = p;
  probarIk(x, y, z, p);
});

// ---------------- Dibujo ----------------
const NS = "http://www.w3.org/2000/svg";
function el(tag, at, parent) { const e = document.createElementNS(NS, tag); for (const k in at) e.setAttribute(k, at[k]); parent && parent.appendChild(e); return e; }
// Vista lateral espejada: el robot se ve desde el otro lado (el brazo apunta a la izquierda)
let espejo = true;
try { espejo = localStorage.getItem("robot4gdl_espejo") !== "0"; } catch {}
function fondo(svg, lateral) {
  svg.innerHTML = "";
  if (lateral) {
    svg.setAttribute("viewBox", espejo ? "-460 -470 620 500" : "-160 -470 620 500");
    const fl = el("g", { transform: espejo ? "scale(-1,1)" : "" }, svg);
    const g = el("g", { stroke: "var(--grid)", "stroke-width": 1 }, fl);
    for (let x = -150; x <= 450; x += 50) el("line", { x1: x, y1: -460, x2: x, y2: 20 }, g);
    for (let z = 0; z <= 450; z += 50) el("line", { x1: -160, y1: -z, x2: 460, y2: -z }, g);
    el("line", { x1: -160, y1: 0, x2: 460, y2: 0, stroke: "var(--muted)", "stroke-width": 2 }, fl);
    el("rect", { x: -40, y: -20, width: 80, height: 20, fill: "var(--ghost)", opacity: .5 }, fl);
    const t = el("text", espejo ? { x: -455, y: 14 } : { x: 455, y: 14, "text-anchor": "end" }, svg); t.textContent = espejo ? "← r (mm)" : "r (mm) →";
    const t2 = el("text", espejo ? { x: 150, y: -450, "text-anchor": "end" } : { x: -150, y: -450 }, svg); t2.textContent = "z ↑  vista lateral";
    return el("g", {}, fl);
  } else {
    const g = el("g", { stroke: "var(--grid)", "stroke-width": 1 }, svg);
    [100, 200, 300, 400].forEach(r => el("circle", { cx: 0, cy: 0, r, fill: "none" }, g));
    el("line", { x1: -410, y1: 0, x2: 410, y2: 0 }, g); el("line", { x1: 0, y1: -410, x2: 0, y2: 410 }, g);
    el("path", { d: "M0 -402 A402 402 0 0 1 0 402", fill: "none", stroke: "var(--ghost)", "stroke-dasharray": "6 6", "stroke-width": 2 }, svg);
    const t = el("text", { x: -410, y: -395 }, svg); t.textContent = "vista superior";
    const t2 = el("text", { x: 405, y: -8, "text-anchor": "end" }, svg); t2.textContent = "X →";
  }
  return el("g", {}, svg);
}
let capaLat = fondo($("side"), true);
const capaSup = fondo($("top"), false);
$("btnEspejo").onclick = () => { espejo = !espejo; try { localStorage.setItem("robot4gdl_espejo", espejo ? "1" : "0"); } catch {} capaLat = fondo($("side"), true); dibujar(); };
function brazoLateral(g, d, ghost) {
  const f = fk(d), P = f.pts.map(([r, z]) => [r, -z]);
  const col = ghost ? "var(--ghost)" : (suelto ? "var(--warn)" : "var(--arm)");
  const attrs = { fill: "none", stroke: col, "stroke-width": ghost ? 6 : 12, "stroke-linecap": "round", "stroke-linejoin": "round" };
  if (ghost) attrs["stroke-dasharray"] = "2 12";
  el("polyline", { ...attrs, points: P.slice(0, 4).map(p => p.join(",")).join(" ") }, g);
  // pinza: cuerpo hasta 70 % de a4 y dos dedos
  const [x3, y3] = P[3], [x4, y4] = P[4], ux = (x4 - x3) / A4, uy = (y4 - y3) / A4;
  const bx = x3 + ux * A4 * .62, by = y3 + uy * A4 * .62;
  el("line", { ...attrs, x1: x3, y1: y3, x2: bx, y2: by }, g);
  const ab = 26 - 18 * (d[4] / 100), nx = -uy, ny = ux;
  for (const s of [-1, 1]) el("line", { ...attrs, "stroke-width": ghost ? 3 : 5, x1: bx + nx * ab * s, y1: by + ny * ab * s, x2: x4 + nx * ab * s, y2: y4 + ny * ab * s }, g);
  el("line", { ...attrs, "stroke-width": ghost ? 3 : 5, x1: bx + nx * 26, y1: by + ny * 26, x2: bx - nx * 26, y2: by - ny * 26 }, g);
  if (!ghost) P.slice(1, 4).forEach(([x, y]) => el("circle", { cx: x, cy: y, r: 9, fill: "var(--panel)", stroke: col, "stroke-width": 4 }, g));
  return f;
}
function brazoSuperior(g, d, ghost) {
  const f = fk(d), col = ghost ? "var(--ghost)" : (suelto ? "var(--warn)" : "var(--arm)");
  const c = Math.cos(f.th1), s = Math.sin(f.th1);
  const pts = f.pts.slice(1).map(([r]) => [r * c, -r * s]);
  pts.push([pts[2][0] - E * s, pts[2][1] - E * c], [pts[3][0] - E * s, pts[3][1] - E * c]);   // la pinza va corrida E mm al costado
  pts.splice(3, 1);
  el("polyline", { points: [[0, 0], ...pts].map(p => p.join(",")).join(" "), fill: "none", stroke: col, "stroke-width": ghost ? 6 : 12, "stroke-linecap": "round", "stroke-dasharray": ghost ? "2 12" : "none" }, g);
  if (!ghost) { el("circle", { cx: 0, cy: 0, r: 34, fill: "none", stroke: col, "stroke-width": 4 }, g); el("circle", { cx: pts[pts.length - 1][0], cy: pts[pts.length - 1][1], r: 8, fill: col }, g); }
  if (!ghost && objetivo) { const [ox, oy] = objetivo; for (const [a, b] of [[12, 12], [12, -12]]) el("line", { x1: ox - a, y1: -oy - b, x2: ox + a, y2: -oy + b, stroke: "var(--danger)", "stroke-width": 4 }, g); }
}
function dibujar() {
  capaLat.innerHTML = ""; capaSup.innerHTML = "";
  brazoLateral(capaLat, cmd, true); brazoSuperior(capaSup, cmd, true);
  const f = brazoLateral(capaLat, real, false); brazoSuperior(capaSup, real, false);
  $("rx").textContent = f.xyz[0].toFixed(0); $("ry").textContent = f.xyz[1].toFixed(0); $("rz").textContent = f.xyz[2].toFixed(0);
  real.forEach((v, i) => { const e = $("real" + i); if (e) e.textContent = v.toFixed(1); });
  if (suelto) marcarEstado(conn ? conn.nombre + " · motores sueltos" : "sueltos", "err");
  else if (conn && !conn.sim && $("estado").className.includes("err") && conn.nombre !== "WiFi") marcarEstado(conn.nombre, "on");
}

// ---------------- PID: gráfica y prueba de escalón ----------------
const hist = [];               // {t (s), ref, med, corr}
let pidOnRobot = false, grabando = null, ultimaPrueba = null, nPrueba = 0;
function datoPid(p) {
  const t = p[13] / 1000;
  if (hist.length && t <= hist[hist.length - 1].t) { if (t < hist[hist.length - 1].t - 1) hist.length = 0; else return; }   // repetido, o el robot se reinició
  const d = { t, ref: p[1], med: p[9], corr: p[11] };
  hist.push(d); while (hist.length && t - hist[0].t > 10) hist.shift();
  if (grabando) grabando.data.push(d);
  if (pidOnRobot !== (p[8] === 1)) { pidOnRobot = p[8] === 1; $("pidOn").checked = pidOnRobot; }
  const e = $("pidEstado");
  e.textContent = pidOnRobot ? "activo · corrección " + (Number.isFinite(d.corr) ? d.corr.toFixed(1) : "0") + "°" : "apagado";
  e.className = "pill" + (pidOnRobot ? " on" : "");
}
$("soporte").checked = soportePot;
$("soporte").onchange = e => { soportePot = e.target.checked; try { localStorage.setItem("robot4gdl_soporte", soportePot ? "1" : "0"); } catch {} };
$("pidOn").onchange = e => enviar("C " + (e.target.checked ? 1 : 0));
$("btnK").onclick = () => enviar("K " + [+$("kp").value || 0, +$("ki").value || 0, +$("kd").value || 0].join(" "));
$("btnLeer").onclick = () => enviar("L");
function colorVar(n) { return getComputedStyle(document.documentElement).getPropertyValue(n).trim() || "#888"; }
function dibujarGraf() {
  const cv = $("graf"), dpr = window.devicePixelRatio || 1, W = cv.clientWidth, H = cv.clientHeight;
  if (cv.width !== Math.round(W * dpr)) { cv.width = Math.round(W * dpr); cv.height = Math.round(H * dpr); }
  const g = cv.getContext("2d"); g.setTransform(dpr, 0, 0, dpr, 0, 0); g.clearRect(0, 0, W, H);
  const datos = grabando ? grabando.data : hist;
  if (datos.length < 2) { g.fillStyle = colorVar("--muted"); g.font = "12px " + colorVar("--mono"); g.fillText("Esperando datos…", 10, 20); return; }
  const tN = datos[datos.length - 1].t, t0 = grabando ? datos[0].t : tN - 10, tSpan = Math.max(grabando ? tN - t0 : 10, .5);
  let lo = Infinity, hi = -Infinity;
  for (const d of datos) for (const v of [d.ref, d.med]) if (Number.isFinite(v)) { lo = Math.min(lo, v); hi = Math.max(hi, v); }
  if (hi - lo < 10) { const m = (hi + lo) / 2; lo = m - 5; hi = m + 5; }
  const pad = (hi - lo) * .12; lo -= pad; hi += pad;
  const L = 34, R = 8, T = 8, B = 18, X = t => L + (t - t0) / tSpan * (W - L - R), Y = v => T + (hi - v) / (hi - lo) * (H - T - B);
  g.strokeStyle = colorVar("--grid"); g.fillStyle = colorVar("--muted"); g.font = "10px " + colorVar("--mono"); g.lineWidth = 1;
  const paso = (hi - lo) > 40 ? 10 : 5;
  for (let v = Math.ceil(lo / paso) * paso; v <= hi; v += paso) { g.beginPath(); g.moveTo(L, Y(v)); g.lineTo(W - R, Y(v)); g.stroke(); g.fillText(v + "°", 2, Y(v) + 3); }
  g.fillText(grabando ? "prueba de escalón" : "últimos 10 s", L + 4, H - 5);
  const linea = (campo, col, ancho, esc) => {
    g.strokeStyle = col; g.lineWidth = ancho; g.beginPath(); let pen = false;
    for (const d of datos) { let v = d[campo]; if (!Number.isFinite(v)) { pen = false; continue; } 
      const x = X(d.t), y = Y(v); pen ? g.lineTo(x, y) : g.moveTo(x, y); pen = true; }
    g.stroke();
  };
  g.save(); g.beginPath(); g.rect(L, T, W - L - R, H - T - B); g.clip();
  linea("corr", colorVar("--warn"), 1.2);
  linea("ref", colorVar("--ghost"), 2);
  linea("med", colorVar("--accent"), 2);
  g.restore();
}
(function bucleGraf() { dibujarGraf(); setTimeout(() => requestAnimationFrame(bucleGraf), 66); })();

function metricas(rec) {
  const d = rec.data.filter(x => Number.isFinite(x.med)); if (d.length < 10) return null;
  const t0 = rec.data[0].t, paso = rec.q1 - rec.q0, sg = Math.sign(paso);
  const fin = d.filter(x => x.t - t0 > 2.4), yf = fin.reduce((s, x) => s + x.med, 0) / Math.max(1, fin.length);
  const y0 = d[0].med, amp = yf - y0;
  const t10 = d.find(x => (x.med - y0) * sg >= .1 * Math.abs(amp)), t90 = d.find(x => (x.med - y0) * sg >= .9 * Math.abs(amp));
  const pico = Math.max(...d.map(x => (x.med - y0) * sg));
  const banda = Math.max(.5, .05 * Math.abs(amp));
  let tEst = 0; for (const x of d) if (Math.abs(x.med - yf) > banda) tEst = x.t - t0;
  return { sub: t10 && t90 ? t90.t - t10.t : NaN, sobre: Math.abs(amp) > .5 ? Math.max(0, (pico - Math.abs(amp)) / Math.abs(amp) * 100) : NaN,
           est: tEst, err: rec.q1 - yf };
}
$("btnEscalon").onclick = async () => {
  const b = $("btnEscalon"); if (grabando) return;
  if (!hist.length || !Number.isFinite(hist[hist.length - 1].med)) { $("pidMsg").textContent = "No llega la medida del sensor: revisa PID_SENSOR en el firmware y el potenciómetro."; return; }
  b.disabled = true;
  const q0 = Math.round(real[1]), q1 = q0 + 20 > 85 ? q0 - 20 : q0 + 20;
  grabando = { q0, q1, data: [], K: [$("kp").value, $("ki").value, $("kd").value], pid: pidOnRobot };
  enviar("Q " + q1); cmd[1] = q1; syncSliders();
  await espera(3000);
  const rec = grabando; grabando = null; ultimaPrueba = rec; $("btnCsv").disabled = false;
  enviar("Q " + q0); cmd[1] = q0; syncSliders();
  const m = metricas(rec); b.disabled = false;
  if (!m) { $("pidMsg").textContent = "La prueba no tuvo suficientes datos (¿estás por WiFi? usa el USB para la gráfica)."; return; }
  nPrueba++;
  const f = v => Number.isFinite(v) ? v.toFixed(2) : "—";
  const tr = document.createElement("tr");
  tr.innerHTML = `<td>${nPrueba} ${rec.pid ? "PID" : "sin PID"}</td><td>${rec.pid ? rec.K[0] : "—"}</td><td>${rec.pid ? rec.K[1] : "—"}</td><td>${rec.pid ? rec.K[2] : "—"}</td><td>${f(m.sub)}</td><td>${Number.isFinite(m.sobre) ? m.sobre.toFixed(1) : "—"}</td><td>${f(m.est)}</td><td>${f(m.err)}</td>`;
  $("tablaRes").hidden = false; $("tablaRes").querySelector("tbody").prepend(tr);
  $("pidMsg").textContent = "Escalón de " + q0 + "° a " + q1 + "°. t sub.: 10 % a 90 %. t est.: hasta quedar dentro de ±5 % (mín. 0.5°). Error final: referencia menos medida al final.";
};
$("btnCsv").onclick = () => {
  if (!ultimaPrueba) return;
  const r = ultimaPrueba, t0 = r.data[0].t;
  const txt = "# escalon J2 " + r.q0 + " -> " + r.q1 + " | PID " + (r.pid ? "Kp=" + r.K[0] + " Ki=" + r.K[1] + " Kd=" + r.K[2] : "apagado") + "\n" +
    "tiempo_s,referencia_grados,medida_grados,correccion_grados\n" +
    r.data.map(d => [(d.t - t0).toFixed(3), d.ref, Number.isFinite(d.med) ? d.med : "", Number.isFinite(d.corr) ? d.corr : ""].join(",")).join("\n");
  const a = document.createElement("a"); a.href = URL.createObjectURL(new Blob([txt], { type: "text/csv" }));
  a.download = "escalon_J2_" + (r.pid ? "con_pid" : "sin_pid") + ".csv"; a.click();
};

// ---------------- Secuencia ----------------
let seq = [], secuenciaActiva = false, pasoActual = -1;
try { seq = JSON.parse(localStorage.getItem("robot4gdl_seq") || "[]"); } catch { seq = []; }
function guardarSeq() { try { localStorage.setItem("robot4gdl_seq", JSON.stringify(seq)); } catch {} }
function actualizarSeq() {
  const ul = $("seq"); ul.innerHTML = "";
  if (!seq.length) { ul.innerHTML = '<li class="empty">Aún no hay poses guardadas.</li>'; }
  seq.forEach((p, i) => {
    const li = document.createElement("li"); if (i === pasoActual && secuenciaActiva) li.className = "now";
    li.innerHTML = `<span class="n">${i + 1}</span><span class="v" title="J1 J2 J3 J4 pinza">${p.j.map(v => Math.round(v)).join("  ")}</span>
      <span class="b"><input type="number" min="0" step="100" value="${p.t}" title="pausa (ms)">
      <button class="sm" data-a="ir" title="Ir a esta pose">Ir</button><button class="sm" data-a="up" title="Subir">▲</button>
      <button class="sm" data-a="del" title="Borrar">✕</button></span>`;
    li.querySelector("input").onchange = e => { p.t = Math.max(0, +e.target.value || 0); guardarSeq(); };
    li.querySelectorAll("button").forEach(b => b.onclick = () => {
      if (b.dataset.a === "ir") irA(p.j, p.j[4]);
      if (b.dataset.a === "up" && i > 0) { [seq[i - 1], seq[i]] = [seq[i], seq[i - 1]]; }
      if (b.dataset.a === "del") seq.splice(i, 1);
      guardarSeq(); actualizarSeq();
    });
    ul.appendChild(li);
  });
  $("btnPlay").disabled = secuenciaActiva || !seq.length; $("btnPlayStop").disabled = !secuenciaActiva;
}
$("btnGuardar").onclick = () => { seq.push({ j: cmd.map(v => Math.round(v * 10) / 10), t: 500 }); guardarSeq(); actualizarSeq(); };
$("btnBorrar").onclick = () => { if (seq.length && confirmarBorrado()) { seq = []; guardarSeq(); actualizarSeq(); } };
function confirmarBorrado() { const b = $("btnBorrar"); if (b.dataset.ok) { delete b.dataset.ok; b.textContent = "Borrar todo"; return true; } b.dataset.ok = 1; b.textContent = "¿Seguro? pulsa otra vez"; setTimeout(() => { delete b.dataset.ok; b.textContent = "Borrar todo"; }, 3000); return false; }
$("btnExp").onclick = () => {
  const a = document.createElement("a");
  a.href = URL.createObjectURL(new Blob([JSON.stringify(seq, null, 1)], { type: "application/json" }));
  a.download = "secuencia_robot.json"; a.click();
};
$("btnImp").onclick = () => $("fileImp").click();
$("fileImp").onchange = async e => {
  try {
    const d = JSON.parse(await e.target.files[0].text());
    if (!Array.isArray(d) || !d.every(p => Array.isArray(p.j) && p.j.length === 5)) throw 0;
    seq = d.map(p => ({ j: p.j.map(Number), t: +p.t || 0 })); guardarSeq(); actualizarSeq(); log("Secuencia importada: " + seq.length + " poses", "info");
  } catch { log("El archivo no es una secuencia válida.", "err"); }
  e.target.value = "";
};
const espera = ms => new Promise(r => setTimeout(r, ms));
async function llegar(objetivo) {
  const t0 = performance.now(); await espera(250);
  while (secuenciaActiva && performance.now() - t0 < 30000) {
    if (!moving && objetivo.every((v, i) => Math.abs(real[i] - v) < 1)) return true;
    await espera(60);
  }
  return false;
}
$("btnPlay").onclick = async () => {
  if (!seq.length) return;
  secuenciaActiva = true; log("Reproduciendo secuencia (" + seq.length + " poses)", "info");
  do {
    for (pasoActual = 0; pasoActual < seq.length && secuenciaActiva; pasoActual++) {
      actualizarSeq();
      const p = seq[pasoActual]; irA(p.j, p.j[4]);
      const objetivo = p.j.map((v, i) => Math.min(LIM[i][1], Math.max(LIM[i][0], v)));
      if (!(await llegar(objetivo))) { if (secuenciaActiva) log("La pose " + (pasoActual + 1) + " no terminó de llegar. Secuencia detenida.", "err"); secuenciaActiva = false; break; }
      await espera(p.t);
    }
  } while (secuenciaActiva && $("loop").checked);
  secuenciaActiva = false; pasoActual = -1; actualizarSeq();
};
$("btnPlayStop").onclick = () => { secuenciaActiva = false; actualizarSeq(); };

// ---------------- Inicio ----------------
actualizarSeq();
if (location.protocol.startsWith("http") && location.hostname && !["localhost", "127.0.0.1"].includes(location.hostname)) {
  usarConexion(conexionWifi());       // la página la está sirviendo el NodeMCU
  log("Conectado por WiFi al robot.", "info");
} else {
  usarConexion(new Sim(), true);
  log("Modo simulación: mueve los controles para practicar. Conecta el NodeMCU por USB y pulsa «Conectar por USB».", "info");
}
dibujar();
</script>
</body>
</html>
)HTML";
