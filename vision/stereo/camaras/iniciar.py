# Copia de ~/vision/iniciar.py: busca las 2 ESP32-CAM y lanza el servidor.py de ESTA carpeta
# (captura bajo demanda, sin ciclo de 6 s).
import http.client
import os
import sys
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor

RED = "10.42.0."
SERVIDOR = Path(__file__).with_name("servidor.py")

def buscar(numero):
    ip = RED + str(numero)
    conexion = http.client.HTTPConnection(
        ip, 80, timeout=1.5
    )

    try:
        conexion.connect()
        conexion.sock.settimeout(8)

        conexion.request("GET", "/capture")
        respuesta = conexion.getresponse()

        if respuesta.status != 200:
            return None

        tipo = respuesta.getheader("Content-Type", "")

        if "image/jpeg" not in tipo:
            return None

        imagen = respuesta.read(2000001)

        if not imagen.startswith(b"\xff\xd8"):
            return None

        if not imagen.endswith(b"\xff\xd9"):
            return None

        print(f"Camara encontrada: {ip}", flush=True)

        return ip

    except Exception:
        return None

    finally:
        conexion.close()


print("Buscando ESP32-CAM en la red RASP-CAM...", flush=True)

with ThreadPoolExecutor(max_workers=32) as executor:
    resultados = list(executor.map(buscar, range(2, 255)))

camaras = [ip for ip in resultados if ip is not None]

print(f"\nCamaras detectadas: {len(camaras)}")

if len(camaras) != 2:
    print("Se necesitan exactamente dos camaras.")
    print("Comprueba sus conexiones y vuelve a ejecutar.")
    sys.exit(1)

if not SERVIDOR.is_file():
    print("No se encontro servidor.py")
    sys.exit(1)

print(f"Camara 1: {camaras[0]}")
print(f"Camara 2: {camaras[1]}")
print("Captura: SOLO cuando se pide (./probar_estereo.sh o el boton de la pagina)")
print("Iniciando servidor web...", flush=True)
print("http://10.42.0.1:8080", flush=True)

os.execv(sys.executable, [
    sys.executable,
    str(SERVIDOR),
    camaras[0],
    camaras[1]
])
