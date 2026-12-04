#!/bin/sh
# Uso: ./cg5.sh fuente.c [-DMACRO=valor ...]
#   Las macros extra (p. ej. -DRELLENO=4, -DT=16) se aplican a las dos
#   compilaciones: la de tiempos y la reducida de cachegrind.
#   La reducida añade además las macros que pide el enunciado:
#     S5-rellenado.c   -> -DNUM_REPS=1
#     S5-bloques.c     -> -DN=300
#     S5-estructuras.c -> -DNUM_REPS=10
#   Variables opcionales:
#     TIEMPOS=0 ./cg5.sh ...   no mide tiempos (solo cachegrind)
#     D1=4096,1,64 ./cg5.sh ...  cambia la D1 (también I1=..., LL=...)
set -e

[ -f "$1" ] || { echo "Uso: $0 fuente.c [-DMACRO=valor ...]" >&2; exit 1; }
SRC=$1; shift
BASE=$(basename "$SRC")

case "$BASE" in
  S5-rellenado.c)   RED="-DNUM_REPS=1" ;;
  S5-bloques.c)     RED="-DN=300" ;;
  S5-estructuras.c) RED="-DNUM_REPS=10" ;;
  *)                RED="-DNUM_REPS=1" ;;
esac

I1=${I1:-32768,8,64}; D1=${D1:-32768,8,64}; LL=${LL:-1048576,16,64}

if [ "${TIEMPOS:-1}" != 0 ]; then
  echo "== Tiempos en la máquina real ($BASE $*) =="
  gcc -O2 "$@" -o prog "$SRC"
  ./prog
  echo
fi

echo "== Cachegrind ($BASE $RED $*) | I1=$I1 D1=$D1 LL=$LL =="
gcc -g -O2 -fno-tree-vectorize $RED "$@" -o prog "$SRC"
valgrind --tool=cachegrind --cache-sim=yes --I1="$I1" --D1="$D1" --LL="$LL" \
  --cachegrind-out-file=cg.out ./prog 2>&1 | grep -vE '^==[0-9]+== *$|Copyright|Using Valgrind|Command:|high-precision'

echo
echo "== Fallos por función ($BASE) =="
cg_annotate --show=Dr,D1mr,DLmr,Dw,D1mw,DLmw cg.out | awk -v src="$BASE" '
  /^-- Function:file summary/ { sec = 1; next }
  /^-- / { sec = 0 }
  /^-----/ { next }
  sec && (/function:file$/ || index($0, src)) { print }
'