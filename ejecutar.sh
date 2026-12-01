#!/usr/bin/env bash
# ejecutar.sh - compila (la primera vez o si cambió algo) y corre el orquestador.
#
#   ./ejecutar.sh                     robot SIMULADO (no se mueve); cámaras reales
#   ./ejecutar.sh --robot-real        mueve el Lite 6 (pide escribir SI)
#   ./ejecutar.sh --foto-frontal F    foto de la cámara frontal en vez de la webcam
#   ./ejecutar.sh --camara N          webcam N (por defecto 0)
#   ./ejecutar.sh --izq F --der F     fotos estéreo en archivo en vez del servidor
#   ./ejecutar.sh --python EXE        Python con el SDK de xArm (para --robot-real)
#
# Antes, en otra terminal, el servidor de las cámaras estéreo:
#   cd ~/Orquestador/estereo_gmp/camaras && python3 iniciar.py
set -euo pipefail
AQUI="$(cd "$(dirname "$0")" && pwd)"
ARGS=()
REAL=0
while [[ $# -gt 0 ]]; do
  case "$1" in
    --robot-real) REAL=1; shift ;;
    -h|--help)    sed -n '2,14p' "$0"; exit 0 ;;
    *)            ARGS+=("$1" "$2"); shift 2 ;;
  esac
done

cmake -S "$AQUI" -B "$AQUI/build" > /dev/null
cmake --build "$AQUI/build" -j4 | grep -E "error|warning|Built target orquestador" || true
[[ -x "$AQUI/build/orquestador" ]] || { echo "No compiló (ver arriba)"; exit 1; }

if [[ $REAL -eq 1 ]]; then
  echo "ATENCIÓN: se va a mover el Lite 6 REAL. Despeja la zona de trabajo."
  read -r -p "Escribe SI para continuar: " ok
  [[ "$ok" == "SI" ]] || { echo "Cancelado."; exit 1; }
  unset ROBOT_SIMULATION
else
  export ROBOT_SIMULATION=1
  echo "== Robot SIMULADO (no se mueve). Para moverlo: ./ejecutar.sh --robot-real"
fi
exec "$AQUI/build/orquestador" ${ARGS[@]+"${ARGS[@]}"}
