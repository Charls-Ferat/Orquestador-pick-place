#!/usr/bin/env python3
"""robot.py - mueve el Lite 6 con las órdenes del orquestador (una línea JSON por orden).

Órdenes (stdin):
  {"cmd":"PICK","ficha":[x,y,z],"base":[x,y,z],"tipo":"BigC"}
  {"cmd":"SALIR"}
Eventos (stdout):
  {"evento":"LISTO"}                  conectado y en HOME
  {"evento":"DEPOSITANDO"}            ficha agarrada y robot sobre su base
  {"evento":"OK"}                     ficha dejada y robot en HOME
  {"evento":"ERROR","error":"..."}    el robot se detiene
  {"evento":"FIN"}                    terminó (en HOME, pinza abierta)
Mensajes de depuración: stderr.  ROBOT_SIMULATION=1: no se conecta, sólo lo dice.
"""
import json
import os
import sys
import time
from contextlib import contextmanager

# ---- Configuración (la de charly_test4.py) ------------------------------------------
ROBOT_IP = "172.23.254.186"
HOME = [0, 9.9, 31.8, 0, 21.9, 0]
ROLL, PITCH, YAW = 180, 0, 0
# Velocidades (charly_test4.py usaba 40 mm/s, 50 mm/s² y HOME a 10 °/s).
VEL_VIAJE, ACC_VIAJE = 150, 800   # mm/s, mm/s²: traslados (sobre la ficha / la base)
VEL_CERCA, ACC_CERCA = 50, 400    # mm/s, mm/s²: últimos 50 mm al bajar y al subir
VEL_HOME, ACC_HOME = 40, 200      # °/s, °/s²: regreso a HOME por articulaciones
APPROACH_HEIGHT = 50.0
SIMULACION = os.environ.get("ROBOT_SIMULATION") == "1"
GRIPPER_DELAY = 0.2 if SIMULACION else 1.5

# El SDK de xArm escribe en stdout: el protocolo usa una copia del stdout real y todo
# lo demás (SDK, print) se va a stderr.
_protocolo = os.fdopen(os.dup(1), "w", buffering=1)
os.dup2(2, 1)


def log(msg):
    print(f"  [robot.py] {msg}", file=sys.stderr, flush=True)


def evento(nombre, **extra):
    _protocolo.write(json.dumps({"evento": nombre, **extra}) + "\n")
    _protocolo.flush()


# ---- Robot simulado (sólo lo que se usa del SDK) --------------------------------------
class BrazoSimulado:
    connected = True

    def __init__(self, ip):
        self.angulos = list(HOME)

    def get_err_warn_code(self): return 0, [0, 0]
    def motion_enable(self, enable=True): return 0
    def set_mode(self, mode): return 0
    def set_state(self, state): return 0
    def get_servo_angle(self): return 0, self.angulos + [0]
    def open_lite6_gripper(self): log("(simulado) pinza abierta"); return 0
    def close_lite6_gripper(self): log("(simulado) pinza cerrada"); return 0
    def stop_lite6_gripper(self): return 0
    def disconnect(self): pass

    def set_servo_angle(self, angle, **_):
        time.sleep(0.5)
        self.angulos = list(angle)
        return 0

    def set_position(self, x, y, z, **_):
        time.sleep(0.5)
        self.angulos = [1, 1, 1, 1, 1, 1]   # ya no está en HOME
        return 0


# ---- Movimiento (de charly_test4.py) ----------------------------------------------------
def check(arm, accion, resultado=0):
    estado, codigos = arm.get_err_warn_code()
    if estado != 0:
        raise RuntimeError(f"{accion}: no se pudo leer el estado del controlador ({estado})")
    error, aviso = codigos
    if resultado != 0 or error != 0:
        raise RuntimeError(f"{accion}: SDK result={resultado}, error={error}, warning={aviso}")


def en_home(arm, tolerancia=2.0):
    resultado, angulos = arm.get_servo_angle()
    check(arm, "leer ángulos", resultado)
    return all(abs(a - b) <= tolerancia for a, b in zip(angulos[:6], HOME))


def move_home(arm):
    if en_home(arm):
        return
    log("regresando a HOME...")
    check(arm, "ir a HOME", arm.set_servo_angle(angle=HOME, speed=VEL_HOME, mvacc=ACC_HOME,
                                                wait=True, is_radian=False))
    if not en_home(arm):
        raise RuntimeError("no llegó a HOME")


def move_xyz(arm, punto, cerca=False):
    """cerca=True: tramo corto junto a la ficha o la base, más lento."""
    x, y, z = punto
    vel, acc = (VEL_CERCA, ACC_CERCA) if cerca else (VEL_VIAJE, ACC_VIAJE)
    log(f"moviendo a X {x:.1f}  Y {y:.1f}  Z {z:.1f}  ({vel} mm/s)")
    check(arm, "antes de moverse")
    check(arm, f"mover a {punto}", arm.set_position(
        x=x, y=y, z=z, roll=ROLL, pitch=PITCH, yaw=YAW,
        speed=vel, mvacc=acc, wait=True, relative=False))


def pinza(arm, cerrar):
    check(arm, "pinza", arm.close_lite6_gripper() if cerrar else arm.open_lite6_gripper())
    time.sleep(GRIPPER_DELAY)
    check(arm, "detener pinza", arm.stop_lite6_gripper())


@contextmanager
def conectar():
    if SIMULACION:
        arm = BrazoSimulado(ROBOT_IP)
    else:
        from xarm.wrapper import XArmAPI
        arm = XArmAPI(ROBOT_IP)
    try:
        if not arm.connected:
            raise RuntimeError(f"no se pudo conectar al Lite 6 en {ROBOT_IP}")
        check(arm, "antes de habilitar")
        check(arm, "habilitar motores", arm.motion_enable(enable=True))
        check(arm, "modo posición", arm.set_mode(0))
        check(arm, "estado", arm.set_state(0))
        time.sleep(0.2 if SIMULACION else 2)
        check(arm, "después de habilitar")
        yield arm
    finally:
        arm.disconnect()


def recoger_y_dejar(arm, ficha, base):
    """pick_and_place de charly_test4.py + aviso DEPOSITANDO sobre la base."""
    fx, fy, fz = ficha
    bx, by, bz = base
    pinza(arm, cerrar=False)
    move_xyz(arm, (fx, fy, fz + APPROACH_HEIGHT))              # sobre la ficha
    move_xyz(arm, (fx, fy, fz), cerca=True)                    # baja
    pinza(arm, cerrar=True)                                    # agarra
    move_xyz(arm, (fx, fy, fz + APPROACH_HEIGHT), cerca=True)  # sube
    move_xyz(arm, (bx, by, bz + APPROACH_HEIGHT))              # sobre la base
    evento("DEPOSITANDO")                                      # mesa libre para las fotos
    move_xyz(arm, (bx, by, bz), cerca=True)                    # baja
    pinza(arm, cerrar=False)                                   # suelta
    move_xyz(arm, (bx, by, bz + APPROACH_HEIGHT), cerca=True)  # se retira
    move_home(arm)


def punto(v, nombre):
    if not (isinstance(v, list) and len(v) == 3 and all(isinstance(c, (int, float)) for c in v)):
        raise ValueError(f"'{nombre}' debe ser [x, y, z]")
    return [float(c) for c in v]


def main():
    log("simulado (no se conecta al robot)" if SIMULACION else f"conectando a {ROBOT_IP}...")
    try:
        with conectar() as arm:
            move_home(arm)
            evento("LISTO")
            for linea in sys.stdin:
                if not linea.strip():
                    continue
                orden = json.loads(linea)
                if orden.get("cmd") == "PICK":
                    log(f"PICK {orden.get('tipo')}: ficha {orden.get('ficha')} -> base {orden.get('base')}")
                    recoger_y_dejar(arm, punto(orden.get("ficha"), "ficha"),
                                    punto(orden.get("base"), "base"))
                    evento("OK")
                elif orden.get("cmd") == "SALIR":
                    break
            move_home(arm)
            pinza(arm, cerrar=False)
            evento("FIN")
    except Exception as e:  # noqa: BLE001 - cualquier falla detiene al robot y se avisa
        log(f"ERROR: {e}")
        evento("ERROR", error=str(e))
        sys.exit(1)


if __name__ == "__main__":
    main()
