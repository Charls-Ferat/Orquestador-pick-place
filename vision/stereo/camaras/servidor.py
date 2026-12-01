"""servidor.py - servidor de las dos ESP32-CAM, captura BAJO DEMANDA (sin ciclo de 6 s).

Lo lanza iniciar.py (en esta carpeta) con las IPs de las dos cámaras:
    python3 servidor.py IP_CAMARA1 IP_CAMARA2 [--bind 10.42.0.1] [--intervalo 0]

Página: http://10.42.0.1:8080  -> las dos últimas fotos y lo que encontró el estéreo
         (una caja por pieza con su tipo G/M/P y su tamaño, y por qué se descartó lo demás).

API (la usan python/pedir_imagenes.py y probar_estereo.sh):
    POST /capturar   toma una foto con cada cámara AHORA y devuelve el estado (JSON)
    GET  /status     estado: ciclo, datos de cada cámara, último resultado
    GET  /image/1    última foto de la cámara 1 (izquierda) - /image/2 la derecha
    POST /resultado  JSON con lo que encontró el estéreo; la página lo dibuja

--intervalo N (> 0) vuelve a capturar sola cada N s, como el servidor original.
"""
import argparse
import http.client
import json
import threading
import time
from concurrent.futures import ThreadPoolExecutor
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from urllib.parse import urlsplit

parser = argparse.ArgumentParser()
parser.add_argument("camara1")
parser.add_argument("camara2")
parser.add_argument("--intervalo", type=float, default=0, help="0 = sólo bajo demanda")
parser.add_argument("--bind", default="10.42.0.1")
parser.add_argument("--puerto", type=int, default=8080)
args = parser.parse_args()

CAMARAS = [args.camara1, args.camara2]
lock = threading.Lock()          # protege estado e imagenes
captura_lock = threading.Lock()  # una captura a la vez (las ESP32 atienden una petición)
estado = {"ciclo": 0, "tiempo_total": 0, "hora": "", "camaras": [], "resultado": None}
imagenes = [None, None]


def capturar(ip):
    """Una foto de una ESP32-CAM (GET /capture). Igual que el servidor original."""
    inicio = time.perf_counter()
    # "IP" (puerto 80, como las ESP32-CAM) o "IP:PUERTO"
    conexion = http.client.HTTPConnection(ip, None if ":" in ip else 80, timeout=10)
    try:
        conexion.request("GET", "/capture", headers={"Connection": "close"})
        respuesta = conexion.getresponse()
        cabeceras = time.perf_counter()
        if respuesta.status != 200:
            raise RuntimeError(f"HTTP {respuesta.status}")
        captura_ms = respuesta.getheader("X-Capture-Ms", "0")
        ancho = respuesta.getheader("X-Width", "?")
        alto = respuesta.getheader("X-Height", "?")
        rssi = respuesta.getheader("X-RSSI", "N/D")
        datos = respuesta.read(2_000_001)
        fin = time.perf_counter()
        if len(datos) > 2_000_000:
            raise RuntimeError("Imagen demasiado grande")
        if not (datos.startswith(b"\xff\xd8") and datos.endswith(b"\xff\xd9")):
            raise RuntimeError("JPEG invalido")
        transferencia_ms = (fin - cabeceras) * 1000
        return {
            "ip": ip, "ok": True, "resolucion": f"{ancho} x {alto}",
            "bytes": len(datos), "kb": round(len(datos) / 1000, 2),
            "captura_ms": round(float(captura_ms), 2),
            "transferencia_ms": round(transferencia_ms, 2),
            "total_ms": round((fin - inicio) * 1000, 2),
            "mbps": round(len(datos) * 8 / max(transferencia_ms, 0.001) / 1000, 2),
            "rssi": rssi,
        }, datos
    except Exception as error:  # noqa: BLE001
        return {"ip": ip, "ok": False, "error": str(error)}, None
    finally:
        conexion.close()


def capturar_ambas():
    """Las dos cámaras a la vez; guarda las fotos y devuelve el estado nuevo."""
    global imagenes
    with captura_lock:
        inicio = time.perf_counter()
        with ThreadPoolExecutor(max_workers=2) as ex:
            resultados = list(ex.map(capturar, CAMARAS))
        total = (time.perf_counter() - inicio) * 1000
        with lock:
            imagenes = [r[1] for r in resultados]
            estado.update(ciclo=estado["ciclo"] + 1, tiempo_total=round(total, 2),
                          hora=time.strftime("%H:%M:%S"),
                          camaras=[r[0] for r in resultados], resultado=None)
            copia = json.loads(json.dumps(estado))
        print(f"\nCaptura {copia['ciclo']} | Total: {total:.2f} ms", flush=True)
        for i, (info, _) in enumerate(resultados):
            print(f"Camara {i + 1}: " + (f"{info['kb']} kB | {info['total_ms']} ms"
                                         if info["ok"] else info["error"]), flush=True)
        return copia


def ciclo_automatico():
    while True:
        capturar_ambas()
        time.sleep(args.intervalo)


HTML = r"""<!DOCTYPE html>
<html lang="es"><head><meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Raspberry Pi - Vision</title>
<style>
* { box-sizing: border-box; }
body { background:#101114; color:#eee; font-family:Arial, sans-serif; margin:0; padding:25px; }
h1 { font-size:26px; margin:0 0 5px; }
.sub { color:#999; margin:0; }
.resumen { background:#1b1d22; border:1px solid #333; padding:20px; border-radius:12px;
           margin:20px 0; display:flex; gap:30px; align-items:center; flex-wrap:wrap; }
.letra { font-size:72px; font-weight:bold; width:110px; height:110px; border-radius:14px;
         display:flex; align-items:center; justify-content:center; background:#333; color:#fff; }
.G { background:#f76707; } .M { background:#228be6; } .P { background:#ae3ec9; }
.valor { font-size:26px; font-weight:bold; }
.forma { background:#1b1d22; border:1px solid #333; padding:18px; border-radius:12px;
         margin-bottom:20px; display:flex; gap:24px; flex-wrap:wrap; align-items:center; }
#lienzo { background:#0c0d10; border-radius:8px; cursor:grab; touch-action:none;
          width:min(480px, 100%); aspect-ratio:4/3; }
.botones button { margin:0 6px 6px 0; padding:6px 12px; font-size:15px; background:#333; }
.botones button.sel { outline:3px solid #ffd43b; }
.camaras { display:grid; grid-template-columns:repeat(2, 1fr); gap:20px; }
.tarjeta { background:#1b1d22; padding:18px; border:1px solid #333; border-radius:12px; }
.foto { position:relative; width:100%; aspect-ratio:4/3; background:#080808; border-radius:6px; }
.foto img, .foto svg { position:absolute; inset:0; width:100%; height:100%; }
pre { font-family:monospace; font-size:14px; line-height:1.7; white-space:pre-wrap; }
button { background:#228be6; color:#fff; border:0; border-radius:8px; padding:10px 18px;
         font-size:16px; cursor:pointer; } button:disabled { background:#555; }
@media(max-width:800px) { .camaras { grid-template-columns:1fr; } }
</style></head><body>
<h1>Sistema de vision artificial</h1>
<p class="sub">Raspberry Pi 5 / ESP32-CAM / captura bajo demanda</p>

<div class="resumen">
  <div class="letra" id="letra">-</div>
  <div>
    <div class="valor" id="titulo">Esperando una captura...</div>
    <pre id="detalle">Corre ./probar_estereo.sh en la Raspberry (o usa el botón: sólo toma las fotos).</pre>
  </div>
  <div style="margin-left:auto"><button id="boton" onclick="tomar()">Tomar fotos</button>
    <p class="sub" id="hora"></p></div>
</div>

<div class="forma" id="forma" hidden>
  <canvas id="lienzo" width="960" height="720"></canvas>
  <div style="flex:1; min-width:240px">
    <h2 style="margin-top:0">Forma 3D</h2>
    <div class="botones" id="botones"></div>
    <pre id="info3d"></pre>
    <p class="sub">Arrastra para girarla. La mitad izquierda la mide la cámara izquierda y la
    derecha la cámara derecha (radio a 25 alturas). Medidas en diámetros de la ficha.</p>
  </div>
</div>

<div class="camaras">
  <div class="tarjeta"><h2>Camara 1 (izquierda)</h2>
    <div class="foto"><img id="foto1" hidden><svg id="caj1" viewBox="0 0 1600 1200"></svg></div>
    <pre id="datos1">Sin imagen</pre></div>
  <div class="tarjeta"><h2>Camara 2 (derecha)</h2>
    <div class="foto"><img id="foto2" hidden><svg id="caj2" viewBox="0 0 1600 1200"></svg></div>
    <pre id="datos2">Sin imagen</pre></div>
</div>

<script>
const NOMBRE = {G: "Grande", M: "Mediana", P: "Pequeña"};
const COLOR = {G: "#f76707", M: "#228be6", P: "#ae3ec9"};
let visto = "";

function cajas(svg, lista, res) {
  const [w, h] = [res.ancho || 1600, res.alto || 1200];
  svg.setAttribute("viewBox", `0 0 ${w} ${h}`);
  // Las etiquetas no deben tapar ninguna pieza ni otra etiqueta.
  const puestas = lista.map(c => ({x: c.caja[0] - 6, y: c.caja[1] - 6,
                                   w: c.caja[2] - c.caja[0] + 12, h: c.caja[3] - c.caja[1] + 12}));
  const choca = (a) => puestas.some(b => a.x < b.x + b.w && b.x < a.x + a.w &&
                                          a.y < b.y + b.h && b.y < a.y + a.h);
  svg.innerHTML = lista.map(c => {
    const [x0, y0, x1, y1] = c.caja, col = c.tipo ? COLOR[c.tipo] : "#ffd43b";
    const l1 = (c.num ? c.num + " " : "") + (c.tipo || "sólo esta cámara");
    const l2 = `${Math.round(x1 - x0)}x${Math.round(y1 - y0)} px` +
               (c.hd != null ? `  H/D ${c.hd.toFixed(2)}` : "");
    const et = {w: Math.max(l1.length, l2.length) * 22 + 20, h: 92, x: x0, y: y1 + 8};
    const lugares = [];
    for (const y of [y1 + 8, y0 - 100, y1 + 108, y0 - 200, y1 + 208, y0 - 300])
      for (const x of [x0, x1 - et.w, x0 - et.w / 2, x1 + 10, x0 - et.w - 10])
        lugares.push([Math.min(Math.max(0, x), w - et.w), Math.min(Math.max(0, y), h - et.h)]);
    [et.x, et.y] = lugares.find(([x, y]) => !choca({...et, x, y})) || lugares[0];
    puestas.push({...et});
    return `<rect x="${x0}" y="${y0}" width="${x1 - x0}" height="${y1 - y0}" fill="none"
              stroke="${col}" stroke-width="${c.tipo ? 6 : 4}" ${c.tipo ? "" : 'stroke-dasharray="14 8"'}/>
            <rect x="${et.x}" y="${et.y}" width="${et.w}" height="${et.h}" fill="${col}" opacity="0.92"/>
            <text font-family="Arial" font-weight="bold" fill="#000" font-size="40">
              <tspan x="${et.x + 10}" y="${et.y + 40}">${l1}</tspan>
              <tspan x="${et.x + 10}" y="${et.y + 82}" font-size="34">${l2}</tspan></text>`;
  }).join("");
}

function mostrarResultado(r) {
  const letra = document.getElementById("letra");
  const tit = document.getElementById("titulo"), det = document.getElementById("detalle");
  if (!r) { letra.textContent = "-"; letra.className = "letra";
            tit.textContent = "Fotos tomadas (sin resultado del estéreo)"; det.textContent = "";
            cajas(document.getElementById("caj1"), [], {}); cajas(document.getElementById("caj2"), [], {});
            return; }
  const t = r.tipos || "";
  letra.textContent = t ? t[0] : "0"; letra.className = "letra " + (t ? t[0] : "");
  tit.textContent = t ? `PIEZA A RECOGER: ${t[0]} (${NOMBRE[t[0]]})` : "No se vio ninguna pieza en las dos cámaras";
  const linea = (c, d) => `${c}: ${d.detectadas} pieza(s) | contornos ${d.contornos}, descartados: ` +
        `tamaño ${d.por_tamano}, no claros por dentro ${d.por_interior}, fondo claro ${d.por_fondo}` +
        (d.por_relleno != null ? `, no llenan su caja ${d.por_relleno}` : "") +
        (d.ignorados ? `, ignorados ${d.ignorados}` : "");
  const hds = (r.medidas || []).map((m, k) => `${k + 1}) ${t[k]} H/D ${m.hd.toFixed(3)}`).join("   ");
  det.textContent = (t ? `Todas (${t.length}, de la más cercana a la más lejana): ${t}\n${hds}\n` : "") +
        linea("Izquierda", r.diag.izq) + "\n" + linea("Derecha  ", r.diag.der) +
        "\nSólo cuentan las piezas que ven LAS DOS cámaras (cajas punteadas: sólo una la vio).";
  for (const [lado, id] of [["izq", "caj1"], ["der", "caj2"]]) {
    const lista = r[lado].map((caja, i) => {
      const k = r.orden.indexOf(i);
      return {caja, tipo: k >= 0 ? t[k] : null, num: k >= 0 ? k + 1 : null,
              hd: k >= 0 && r.medidas ? r.medidas[k].hd : null};
    });
    cajas(document.getElementById(id), lista, r);
  }
}

// ---------- Forma 3D: superficie de revolución con el perfil medido ----------
const v3 = {res: null, k: 0, giro: 0.6, incl: 0.45, arrastre: null, ultimo: 0};

function radio(m, z, lado) {   // z = índice de altura, lado: "perfilIzq" / "perfilDer"
  const p = m[lado] || [];
  const r = p[z];
  if (r > 0.05) return r;
  const val = p.filter(x => x > 0.05);   // sin medida a esa altura: el promedio de la mitad
  return val.length ? val.reduce((a, b) => a + b, 0) / val.length : 0.5;
}

function dibujar3d() {
  const cv = document.getElementById("lienzo"), g = cv.getContext("2d");
  const W = cv.width, H = cv.height;
  g.clearRect(0, 0, W, H);
  const r = v3.res;
  if (!r || !r.medidas || !r.medidas.length) return;
  const k = Math.min(v3.k, r.medidas.length - 1), m = r.medidas[k], tipo = r.tipos[k];
  const NZ = (m.perfilIzq || []).length || 25, NF = 56, hd = Math.max(m.hd, 0.05);
  const base = {G: [247, 103, 7], M: [34, 139, 230], P: [174, 62, 201]}[tipo] || [200, 200, 200];
  // punto de la superficie: fi = ángulo alrededor del eje (0 = hacia la derecha de la foto)
  const punto = (iz, fi) => {
    const w = (1 - Math.cos(fi)) / 2;   // 1 = mitad izquierda, 0 = mitad derecha
    const rr = w * radio(m, iz, "perfilIzq") + (1 - w) * radio(m, iz, "perfilDer");
    return [rr * Math.cos(fi), rr * Math.sin(fi), hd * iz / (NZ - 1)];
  };
  const cg = Math.cos(v3.giro), sg = Math.sin(v3.giro), ci = Math.cos(v3.incl), si = Math.sin(v3.incl);
  const esc = Math.min(W, H) * 0.62 / Math.max(1.2, hd + 0.6);
  const ver = (p) => {   // giro alrededor de z, luego inclinación; devuelve [x, y, profundidad]
    const x = p[0] * cg - p[1] * sg, y = p[0] * sg + p[1] * cg, z = p[2] - hd / 2;
    // vista desde arriba y de frente: lo de atrás (y > 0) sube en pantalla y queda más lejos
    return [W / 2 + x * esc, H / 2 - (z * ci + y * si) * esc, y * ci - z * si];
  };
  const luz = [-0.4, -0.6, 0.7], nl = Math.hypot(...luz);
  const caras = [];
  const agregar = (pts) => {
    const a = pts[0], b = pts[1], c = pts[2];
    const u = [b[0] - a[0], b[1] - a[1], b[2] - a[2]], v = [c[0] - a[0], c[1] - a[1], c[2] - a[2]];
    let n = [u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]];
    const ln = Math.hypot(...n) || 1; n = n.map(x => x / ln);
    const luzv = Math.max(0, (n[0] * luz[0] + n[1] * luz[1] + n[2] * luz[2]) / nl);
    const pv = pts.map(ver);
    caras.push({pv, prof: pv.reduce((s, q) => s + q[2], 0) / pv.length, f: 0.35 + 0.65 * luzv});
  };
  for (let iz = 0; iz < NZ - 1; iz++)
    for (let j = 0; j < NF; j++) {
      const f0 = 2 * Math.PI * j / NF, f1 = 2 * Math.PI * (j + 1) / NF;
      agregar([punto(iz, f0), punto(iz, f1), punto(iz + 1, f1), punto(iz + 1, f0)]);
    }
  const centro = [0, 0, hd];
  for (let j = 0; j < NF; j++)
    agregar([centro, punto(NZ - 1, 2 * Math.PI * j / NF), punto(NZ - 1, 2 * Math.PI * (j + 1) / NF)]);
  // sombra en la mesa
  g.fillStyle = "rgba(0,0,0,0.5)"; g.beginPath();
  for (let j = 0; j <= NF; j++) {
    const p = ver([0.62 * Math.cos(2 * Math.PI * j / NF), 0.62 * Math.sin(2 * Math.PI * j / NF), 0]);
    j ? g.lineTo(p[0], p[1]) : g.moveTo(p[0], p[1]);
  }
  g.fill();
  caras.sort((a, b) => b.prof - a.prof);   // de atrás hacia adelante
  for (const c of caras) {
    const col = `rgb(${base.map(x => Math.round(x * c.f)).join(",")})`;
    g.fillStyle = col; g.strokeStyle = col; g.lineWidth = 1;
    g.beginPath(); c.pv.forEach((q, i) => i ? g.lineTo(q[0], q[1]) : g.moveTo(q[0], q[1]));
    g.closePath(); g.fill(); g.stroke();
  }
  document.getElementById("info3d").textContent =
    `Pieza ${k + 1} de ${r.medidas.length}: ${tipo} (${NOMBRE[tipo]})\n` +
    `Altura / diámetro: ${m.hd.toFixed(3)}\nAlto / ancho en la foto: ${m.rel.toFixed(3)}`;
}

function mostrar3d(r) {
  v3.res = r;
  const caja = document.getElementById("forma");
  caja.hidden = !(r && r.medidas && r.medidas.length && r.medidas[0].perfilIzq);
  if (caja.hidden) return;
  v3.k = 0;
  const bs = document.getElementById("botones");
  bs.innerHTML = r.medidas.map((_, k) =>
    `<button onclick="v3.k=${k}; marcar(); dibujar3d()">${k + 1} ${r.tipos[k]}</button>`).join("");
  marcar(); dibujar3d();
}
function marcar() {
  [...document.querySelectorAll("#botones button")].forEach((b, k) => b.classList.toggle("sel", k === v3.k));
}

(function () {   // girar con el mouse o el dedo; si nadie la toca, gira sola
  const cv = document.getElementById("lienzo");
  cv.addEventListener("pointerdown", e => { v3.arrastre = [e.clientX, e.clientY]; cv.setPointerCapture(e.pointerId); });
  cv.addEventListener("pointermove", e => {
    if (!v3.arrastre) return;
    v3.giro += (e.clientX - v3.arrastre[0]) * 0.01;
    v3.incl = Math.max(-0.2, Math.min(1.4, v3.incl + (e.clientY - v3.arrastre[1]) * 0.01));
    v3.arrastre = [e.clientX, e.clientY]; v3.ultimo = Date.now(); dibujar3d();
  });
  cv.addEventListener("pointerup", () => { v3.arrastre = null; });
  setInterval(() => {
    if (!v3.arrastre && Date.now() - v3.ultimo > 3000 && v3.res) { v3.giro += 0.02; dibujar3d(); }
  }, 40);
})();

async function actualizar() {
  try {
    const d = await (await fetch("/status", {cache: "no-store"})).json();
    const clave = d.ciclo + "|" + JSON.stringify(d.resultado);
    if (clave === visto) return;
    visto = clave;
    document.getElementById("hora").textContent = d.ciclo ? `Captura ${d.ciclo} - ${d.hora}` : "";
    d.camaras.forEach((c, i) => {
      const n = i + 1, foto = document.getElementById("foto" + n), info = document.getElementById("datos" + n);
      if (!c.ok) { foto.hidden = true; info.textContent = "Error: " + c.error; return; }
      foto.src = `/image/${n}?v=${d.ciclo}`; foto.hidden = false;
      info.textContent = [`IP: ${c.ip}`, `Resolucion: ${c.resolucion}`, `Tamano: ${c.kb} kB`,
        `Captura: ${c.captura_ms} ms`, `Tiempo total: ${c.total_ms} ms`, `Senal: ${c.rssi} dBm`].join("\n");
    });
    if (d.ciclo) { mostrarResultado(d.resultado); mostrar3d(d.resultado); }
  } catch (e) { document.getElementById("titulo").textContent = "Sin conexión con el servidor"; }
}

async function tomar() {
  const b = document.getElementById("boton"); b.disabled = true;
  try { await fetch("/capturar", {method: "POST"}); } finally { b.disabled = false; actualizar(); }
}

setInterval(actualizar, 700);
actualizar();
</script></body></html>
"""


class Servidor(BaseHTTPRequestHandler):
    def enviar(self, datos, tipo, status=200):
        self.send_response(status)
        self.send_header("Content-Type", tipo)
        self.send_header("Content-Length", len(datos))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        try:
            self.wfile.write(datos)
        except (BrokenPipeError, ConnectionResetError):
            pass

    def do_GET(self):
        ruta = urlsplit(self.path).path
        if ruta == "/":
            self.enviar(HTML.encode("utf-8"), "text/html; charset=utf-8")
        elif ruta == "/status":
            with lock:
                datos = json.dumps(estado).encode()
            self.enviar(datos, "application/json")
        elif ruta in ("/image/1", "/image/2"):
            with lock:
                foto = imagenes[int(ruta[-1]) - 1]
            if foto is None:
                self.enviar(b"Sin imagen", "text/plain", 404)
            else:
                self.enviar(foto, "image/jpeg")
        else:
            self.send_error(404)

    def do_POST(self):
        ruta = urlsplit(self.path).path
        largo = int(self.headers.get("Content-Length") or 0)
        cuerpo = self.rfile.read(largo) if largo else b""
        if ruta == "/capturar":
            self.enviar(json.dumps(capturar_ambas()).encode(), "application/json")
        elif ruta == "/resultado":
            try:
                resultado = json.loads(cuerpo)
            except json.JSONDecodeError:
                self.enviar(b"JSON invalido", "text/plain", 400)
                return
            with lock:
                estado["resultado"] = resultado
            print(f"Resultado: {resultado.get('tipos') or 'ninguna pieza'}", flush=True)
            self.enviar(b"{}", "application/json")
        else:
            self.send_error(404)

    def log_message(self, *a):
        pass


servidor = ThreadingHTTPServer((args.bind, args.puerto), Servidor)
if args.intervalo > 0:
    threading.Thread(target=ciclo_automatico, daemon=True).start()
print(f"Servidor: http://{args.bind}:{args.puerto}")
print("Captura: " + (f"cada {args.intervalo} s" if args.intervalo > 0 else "sólo bajo demanda"))
try:
    servidor.serve_forever()
except KeyboardInterrupt:
    pass
finally:
    servidor.server_close()
