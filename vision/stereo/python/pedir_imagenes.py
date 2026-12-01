#!/usr/bin/env python3
"""pedir_imagenes.py - pide las dos fotos estéreo y se las pasa al C (src/estereo/estereo.c).

Lo lanza estereo.c (no hace falta correrlo a mano). Escribe en stdout, SIN cabecera:
    foto izquierda RGB888 (alto*ancho*3 bytes, fila por fila) + foto derecha igual
y termina con código 0. Cualquier mensaje va a stderr. Si algo falla: código 1 y
no escribe nada en stdout (el C lo detecta y no clasifica).

Modos:
  * servidor (por defecto): el servidor de las cámaras que deja corriendo
        cd ~/Algoritmo_Pi5/camaras && python3 iniciar.py      (http://10.42.0.1:8080)
    Se le pide UNA captura ahora (POST /capturar) y se bajan /image/1 y /image/2.
    Con el servidor viejo (~/vision, captura cada 6 s) se espera su siguiente ciclo.
    Cámara 1 = izquierda, cámara 2 = derecha (iniciar.py las ordena por IP); si es al
    revés usa --invertir.
        --servidor http://10.42.0.1:8080
  * directo: GET /capture a cada ESP32-CAM (sólo si servidor.py NO está corriendo,
    para no pedirles fotos a la vez):  --ip-izq 10.42.0.23 --ip-der 10.42.0.57
  * archivos (pruebas): --izq foto_izq.jpg --der foto_der.jpg

El tamaño debe ser EXACTAMENTE --ancho x --alto (el de librerias/estereo; las ESP32-CAM
están en UXGA = 1600x1200): no se redimensiona, la clasificación depende de los píxeles.

  --guardar DIR   además guarda las fotos recibidas (estereo_izq.jpg / estereo_der.jpg)
"""
import argparse
import http.client
import io
import json
import os
import sys
import time
import urllib.error
import urllib.request
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

MAX_JPEG = 2_000_001
SERVIDOR = "http://10.42.0.1:8080"


def log(msg):
    print(f"[pedir_imagenes] {msg}", file=sys.stderr, flush=True)


def jpeg_valido(datos, quien):
    if not (datos.startswith(b"\xff\xd8") and datos.endswith(b"\xff\xd9")):
        raise RuntimeError(f"{quien}: JPEG incompleto ({len(datos)} bytes)")
    return datos


# ---- modo servidor (iniciar.py / servidor.py) --------------------------------------
def http_get(url, timeout=10):
    with urllib.request.urlopen(url, timeout=timeout) as r:
        return r.read(MAX_JPEG)


def estado(servidor):
    return json.loads(http_get(servidor + "/status", timeout=5))


def capturar_ahora(servidor):
    """Servidor bajo demanda (camaras/servidor.py): POST /capturar. None si es el viejo."""
    pet = urllib.request.Request(servidor + "/capturar", data=b"", method="POST")
    try:
        with urllib.request.urlopen(pet, timeout=30) as r:
            e = json.loads(r.read())
    except urllib.error.HTTPError as err:
        if err.code in (404, 405, 501):
            return None   # servidor original de ~/vision: no tiene /capturar
        raise
    revisar_camaras(e.get("camaras", []))
    ciclo = int(e.get("ciclo", 0))
    log(f"captura {ciclo}: " + ", ".join(f"cámara {i + 1} = {c.get('ip')} ({c.get('resolucion')})"
                                          for i, c in enumerate(e["camaras"])))
    izq = jpeg_valido(http_get(servidor + "/image/1"), "cámara 1")
    der = jpeg_valido(http_get(servidor + "/image/2"), "cámara 2")
    if int(estado(servidor).get("ciclo", 0)) != ciclo:
        raise RuntimeError("alguien más pidió una captura al mismo tiempo; vuelve a intentar")
    return izq, der


def revisar_camaras(camaras):
    if len(camaras) != 2:
        raise RuntimeError(f"el servidor tiene {len(camaras)} cámara(s), se necesitan 2")
    malas = [f"cámara {i + 1} ({c.get('ip', '?')}): {c.get('error', '?')}"
             for i, c in enumerate(camaras) if not c.get("ok")]
    if malas:
        raise RuntimeError("falló la captura: " + "; ".join(malas))


def desde_servidor(servidor, espera_max=20.0):
    try:
        fotos = capturar_ahora(servidor)
        if fotos is not None:
            return fotos
        log("AVISO: es el servidor viejo de ~/vision (captura cada 6 s). Para capturar sólo "
            "al correr esto: cd ~/Algoritmo_Pi5/camaras && python3 iniciar.py")
        e0 = estado(servidor)
    except (urllib.error.URLError, OSError) as e:
        raise RuntimeError(
            f"no responde el servidor de las cámaras en {servidor} ({e}). Arráncalo "
            "primero:  cd ~/Algoritmo_Pi5/camaras && python3 iniciar.py") from None
    ciclo0 = int(e0.get("ciclo", 0))
    log(f"servidor {servidor}: ciclo {ciclo0}; esperando la siguiente captura...")

    limite = time.monotonic() + espera_max
    while True:
        time.sleep(0.25)
        e = estado(servidor)
        ciclo = int(e.get("ciclo", 0))
        if ciclo > ciclo0:
            camaras = e.get("camaras", [])
            revisar_camaras(camaras)
            izq = jpeg_valido(http_get(servidor + "/image/1"), "cámara 1")
            der = jpeg_valido(http_get(servidor + "/image/2"), "cámara 2")
            if int(estado(servidor).get("ciclo", 0)) == ciclo:   # las dos del mismo ciclo
                log(f"ciclo {ciclo}: cámara 1 = {camaras[0].get('ip')} "
                    f"({camaras[0].get('resolucion')}), cámara 2 = {camaras[1].get('ip')} "
                    f"({camaras[1].get('resolucion')})")
                return izq, der
            ciclo0 = ciclo   # cambió mientras se bajaban: se espera el siguiente
        if time.monotonic() > limite:
            raise RuntimeError(f"el servidor no hizo una captura nueva en {espera_max:.0f} s")


# ---- modo directo (ESP32-CAM, GET /capture) ------------------------------------------
def pedir_jpeg(ip, timeout=10.0):
    con = http.client.HTTPConnection(ip, 80, timeout=timeout)
    try:
        con.request("GET", "/capture", headers={"Connection": "close"})
        r = con.getresponse()
        if r.status != 200:
            raise RuntimeError(f"{ip}: HTTP {r.status}")
        return jpeg_valido(r.read(MAX_JPEG), ip)
    finally:
        con.close()


def a_rgb(fuente, ancho, alto, nombre):
    from PIL import Image  # python3-pil
    with Image.open(io.BytesIO(fuente) if isinstance(fuente, bytes) else fuente) as im:
        im = im.convert("RGB")
        if im.size != (ancho, alto):
            raise RuntimeError(f"{nombre}: la foto mide {im.size[0]}x{im.size[1]} y la biblioteca "
                               f"estéreo espera {ancho}x{alto} (no se redimensiona). Regenera "
                               "librerias/estereo con ese tamaño (generar_librerias).")
        return im.tobytes()


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--ancho", type=int, required=True)
    ap.add_argument("--alto", type=int, required=True)
    ap.add_argument("--servidor", default=SERVIDOR)
    ap.add_argument("--invertir", action="store_true", help="cámara 2 = izquierda")
    ap.add_argument("--izq")
    ap.add_argument("--der")
    ap.add_argument("--ip-izq")
    ap.add_argument("--ip-der")
    ap.add_argument("--guardar")
    a = ap.parse_args()
    if bool(a.izq) != bool(a.der) or bool(a.ip_izq) != bool(a.ip_der):
        raise RuntimeError("--izq/--der y --ip-izq/--ip-der van en pareja")

    jpegs = None
    if a.izq:
        log(f"modo archivos: {a.izq} | {a.der}")
        fuentes = [a.izq, a.der]
    elif a.ip_izq:
        log(f"modo directo: {a.ip_izq} (izq) y {a.ip_der} (der)")
        with ThreadPoolExecutor(max_workers=2) as ex:
            jpegs = list(ex.map(pedir_jpeg, (a.ip_izq, a.ip_der)))
        fuentes = list(jpegs)
    else:
        jpegs = list(desde_servidor(a.servidor.rstrip("/")))
        fuentes = list(jpegs)
    if a.invertir:
        fuentes.reverse()
        if jpegs:
            jpegs.reverse()

    izq = a_rgb(fuentes[0], a.ancho, a.alto, "izquierda")
    der = a_rgb(fuentes[1], a.ancho, a.alto, "derecha")

    if a.guardar and jpegs:
        d = Path(a.guardar)
        d.mkdir(parents=True, exist_ok=True)
        (d / "estereo_izq.jpg").write_bytes(jpegs[0])
        (d / "estereo_der.jpg").write_bytes(jpegs[1])
        log(f"fotos guardadas en {d}")

    out = sys.stdout.buffer   # todo listo: recién ahora se escribe (o todo o nada)
    out.write(izq)
    out.write(der)
    out.flush()
    log(f"enviadas 2 fotos de {a.ancho}x{a.alto}")


if __name__ == "__main__":
    try:
        main()
    except BrokenPipeError:
        os._exit(1)
    except Exception as e:  # noqa: BLE001 - cualquier error termina con código 1
        log(f"ERROR: {e}")
        sys.exit(1)
