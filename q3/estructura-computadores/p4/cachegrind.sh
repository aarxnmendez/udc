#!/bin/sh
# Uso: ./cachegrind.sh [fuente.c] [N]
#   fuente.c  programa a analizar (por defecto codigos/S4-intercambio.c)
#   N         tamaño para la versión reducida (por defecto 1000)
set -e

SRC=${1:-codigos/S4-intercambio.c}
N=${2:-1000}
CG="valgrind --tool=cachegrind --cache-sim=yes --I1=32768,8,64 --D1=32768,8,64 --LL=1048576,16,64"

echo "== Tiempos en la máquina real ($SRC) =="
gcc -O2 -o prog "$SRC"
./prog

echo
echo "== Versión reducida (N=$N, NUM_REPS=1) bajo cachegrind =="
gcc -g -O2 -fno-tree-vectorize -DN="$N" -DNUM_REPS=1 -o prog "$SRC"
$CG --cachegrind-out-file=cg.out ./prog

echo
# cg_annotate también lista las funciones del cargador dinámico de glibc
# (dl-lookup.c, strcmp.S...), que no interesan y cuyo fuente no está
# disponible; nos quedamos solo con las líneas del programa analizado.
# El informe completo sigue en cg.out (cg_annotate cg.out).
BASE=$(basename "$SRC")
echo "== Fallos por función ($BASE) =="
cg_annotate cg.out | awk -v src="$BASE" '
  /^-- Function:file summary/ { sec = "fn"; next }
  /^-- Annotated source file:/ {
    sec = index($0, src) ? "src" : ""
    if (sec) print "\n== Código anotado (" src ") =="
    next
  }
  /^-- Annotation summary/ { sec = "" }
  /^-----/ { next }
  sec == "fn" && (/function:file$/ || index($0, src)) { print }
  sec == "src" { print }
'
