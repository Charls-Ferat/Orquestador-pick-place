#!/usr/bin/env python3
"""calibrar.py - actualiza calibracion.txt (cámara frontal -> robot) del orquestador.

  python3 calibrar.py                          pide los 6 puntos, uno por uno
  python3 calibrar.py --desde ARCHIVO          toma los 6 puntos de un AffineTrans.cpp o de
                                               src/afin.hpp (lo que diga camera = y robot =)
  python3 calibrar.py --ver                    muestra la calibración actual y su error
  python3 calibrar.py --probar 908 182         convierte un punto de la cámara a robot
  python3 calibrar.py --z-ficha M 5.7          cambia la Z para agarrar (G, M o P)
  python3 calibrar.py --z-base BigC 70         cambia la Z de una base (BigC, MediumC, SmallC)

Cada punto es un mismo lugar visto por la cámara frontal (px, foto 1920x1080, origen ABAJO
a la izquierda: lo que imprime test_vision, p. ej. "point 85: xy=(...)") y por el robot
(X, Y en mm: mueve el robot a ese lugar y lee su posición).

Antes de guardar muestra cuánto se equivoca en cada punto. El ajuste usa los primeros 4
puntos, igual que AffineTrans.cpp; los puntos 5 y 6 sirven para comprobarlo. La calibración
anterior queda en calibracion_anterior.txt. No hace falta recompilar el orquestador.
"""
import argparse
import re
import shutil
import sys
from pathlib import Path

ARCHIVO = Path(__file__).resolve().with_name("../config/calibracion.txt")
ZF = ("G", "M", "P")
ZB = ("BigC", "MediumC", "SmallC")
AVISO_MM = 5.0   # error a partir del cual se avisa


def leer(ruta=ARCHIVO):
    puntos, zf, zb = [], {}, {}
    for linea in ruta.read_text().splitlines():
        p = linea.split("#")[0].split()
        if not p:
            continue
        if p[0] == "punto":
            puntos.append(tuple(float(v) for v in p[1:5]))
        elif p[0] == "z_ficha":
            zf[p[1]] = float(p[2])
        elif p[0] == "z_base":
            zb[p[1]] = float(p[2])
    return puntos, zf, zb


def escribir(puntos, zf, zb, ruta=ARCHIVO):
    if ruta.exists():
        shutil.copy(ruta, ruta.with_name("calibracion_anterior.txt"))
    filas = "\n".join(f"punto {cx:g} {cy:g}   {rx:g} {ry:g}" for cx, cy, rx, ry in puntos)
    ruta.write_text(f"""# calibracion.txt - lo lee el orquestador al arrancar (no hace falta recompilar).
# Para cambiarlo usa:  python3 calibrar.py   (revisa el error antes de guardar)
#
# punto  x_camara y_camara   X_robot Y_robot
#   cámara frontal en px (foto 1920x1080, origen ABAJO a la izquierda, como test_vision)
#   robot BASE en mm. Se usan los primeros 4 puntos para el ajuste, como AffineTrans.cpp;
#   los otros 2 sirven para medir el error.
{filas}

# Z para agarrar cada tipo de ficha (mm)
""" + "".join(f"z_ficha {k} {zf[k]:g}\n" for k in ZF) + """
# Z de cada base para dejar la ficha (mm)
""" + "".join(f"z_base {k} {zb[k]:g}\n" for k in ZB))


def resolver3(A, b):
    """Gauss con pivoteo, igual que solve3() de AffineTrans.cpp."""
    M = [list(A[i]) + [b[i]] for i in range(3)]
    for i in range(3):
        piv = max(range(i, 3), key=lambda j: abs(M[j][i]))
        if abs(M[piv][i]) < 1e-12:
            raise ValueError("los puntos están alineados o repetidos: no sirven para calibrar")
        M[i], M[piv] = M[piv], M[i]
        M[i] = [v / M[i][i] for v in M[i]]
        for k in range(3):
            if k != i:
                M[k] = [a - M[k][i] * c for a, c in zip(M[k], M[i])]
    return [M[i][3] for i in range(3)]


def ajustar(puntos):
    """calibrate() de AffineTrans.cpp: mínimos cuadrados con los primeros 4 puntos."""
    ATA = [[0.0] * 3 for _ in range(3)]
    ATX, ATY = [0.0] * 3, [0.0] * 3
    for cx, cy, rx, ry in puntos[:4]:
        v = (cx, cy, 1.0)
        for r in range(3):
            for c in range(3):
                ATA[r][c] += v[r] * v[c]
            ATX[r] += v[r] * rx
            ATY[r] += v[r] * ry
    a, b, tx = resolver3(ATA, ATX)
    c, d, ty = resolver3(ATA, ATY)
    return lambda x, y: (a * x + b * y + tx, c * x + d * y + ty)


def informe(puntos):
    T = ajustar(puntos)
    print("\n  #   cámara (px)          robot real (mm)     calculado (mm)      error")
    peor = 0.0
    for i, (cx, cy, rx, ry) in enumerate(puntos, 1):
        x, y = T(cx, cy)
        e = ((x - rx) ** 2 + (y - ry) ** 2) ** 0.5
        peor = max(peor, e)
        uso = "ajuste" if i <= 4 else "prueba"
        marca = "  <-- revisar" if e > AVISO_MM else ""
        print(f"  {i} ({uso})  ({cx:7.1f},{cy:7.1f})  ({rx:7.1f},{ry:7.1f})  "
              f"({x:7.1f},{y:7.1f})  {e:5.1f} mm{marca}")
    print(f"\n  Error máximo: {peor:.1f} mm" + ("" if peor <= AVISO_MM else
          f"  (más de {AVISO_MM:g} mm: algún punto está mal medido o tecleado)"))
    return T, peor


def pedir_puntos(actuales):
    print("Escribe los 6 puntos (Enter = deja el valor actual).")
    nuevos = []
    for i in range(6):
        cx, cy, rx, ry = actuales[i] if i < len(actuales) else (None,) * 4
        cam = pedir(f"\nPunto {i + 1} - cámara  x y (px) [{cx} {cy}]: ", (cx, cy))
        rob = pedir(f"Punto {i + 1} - robot   X Y (mm) [{rx} {ry}]: ", (rx, ry))
        nuevos.append((*cam, *rob))
    return nuevos


def pedir(texto, actual):
    while True:
        t = input(texto).replace(",", " ").split()
        if not t and None not in actual:
            return actual
        try:
            if len(t) == 2:
                return float(t[0]), float(t[1])
        except ValueError:
            pass
        print("  Escribe dos números separados por espacio, p. ej.: 808.9 709.5")


def desde_cpp(ruta):
    texto = Path(ruta).read_text()
    pares = {}
    for nombre in ("camera", "robot"):
        m = re.search(r"\b" + nombre + r"\s*=\s*\{(.*?)\};", texto, re.S)
        if not m:
            raise ValueError(f"no encontré '{nombre} = {{{{ ... }}}};' en {ruta}")
        num = r"(-?\d+(?:\.\d*)?)"
        pares[nombre] = [(float(a), float(b)) for a, b in
                         re.findall(r"\{\s*" + num + r"\s*,\s*" + num + r"\s*\}", m.group(1))]
        if len(pares[nombre]) != 6:
            raise ValueError(f"'{nombre}' tiene {len(pares[nombre])} puntos y deben ser 6")
    return [(c[0], c[1], r[0], r[1]) for c, r in zip(pares["camera"], pares["robot"])]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--desde", metavar="ARCHIVO.cpp")
    ap.add_argument("--ver", action="store_true")
    ap.add_argument("--probar", nargs=2, type=float, metavar=("X_PX", "Y_PX"))
    ap.add_argument("--z-ficha", nargs=2, metavar=("G|M|P", "Z"))
    ap.add_argument("--z-base", nargs=2, metavar=("BASE", "Z"))
    a = ap.parse_args()

    puntos, zf, zb = leer()

    if a.ver or a.probar:
        T, _ = informe(puntos)
        print("\n  Z para agarrar: " + ", ".join(f"{k} {zf[k]:g}" for k in ZF))
        print("  Z de las bases: " + ", ".join(f"{k} {zb[k]:g}" for k in ZB))
        if a.probar:
            x, y = T(*a.probar)
            print(f"\n  Cámara ({a.probar[0]:g}, {a.probar[1]:g}) px  ->  robot X {x:.1f}  Y {y:.1f} mm")
        return

    if a.z_ficha or a.z_base:
        for par, tabla, validos in ((a.z_ficha, zf, ZF), (a.z_base, zb, ZB)):
            if par:
                if par[0] not in validos:
                    sys.exit(f"'{par[0]}' no es válido; usa {', '.join(validos)}")
                tabla[par[0]] = float(par[1])
        escribir(puntos, zf, zb)
        print("Guardado en", ARCHIVO)
        return

    nuevos = desde_cpp(a.desde) if a.desde else pedir_puntos(puntos)
    _, peor = informe(nuevos)
    if input("\n¿Guardar esta calibración? (s/n): ").strip().lower() not in ("s", "si", "sí"):
        print("No se guardó nada.")
        return
    escribir(nuevos, zf, zb)
    print(f"Guardado en {ARCHIVO} (la anterior quedó en calibracion_anterior.txt).")
    print("No hace falta recompilar: la próxima vez que corras ./ejecutar.sh ya la usa.")


if __name__ == "__main__":
    try:
        main()
    except (ValueError, OSError) as e:
        sys.exit(f"ERROR: {e}")
    except (KeyboardInterrupt, EOFError):
        sys.exit("\nCancelado: no se guardó nada.")
