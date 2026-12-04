#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>

/*
 * Para forzar conflictos sistemáticos en una caché de 32 KiB, 8 vías y 64
 * B/línea:
 *  - el tamaño de cada fila (N doubles) es múltiplo de 32 KiB / 8 = 4 KiB = 512
 * doubles
 *  - el número de filas (M) no supera el número de líneas de la caché: 32 KiB /
 * 64 B = 512
 */
#ifndef M
#define M 64
#endif

#ifndef N
#define N 512
#endif

#ifndef NUM_REPS
#define NUM_REPS 1000
#endif

#ifndef RELLENO
#define RELLENO 8
#endif

/* Mide el tiempo de f(); el puntero volatile impide que el compilador la
   inserte en main, para que cg_annotate muestre sus fallos por separado */
#define MIDE(f)                                                                \
  do {                                                                         \
    double f1, fl1, f2, fl2, r;                                                \
    double (*volatile pf)(void) = f;                                           \
    myGetTime(&f1, &fl1);                                                      \
    r = pf();                                                                  \
    myGetTime(&f2, &fl2);                                                      \
    printf("%-12s R: %lf  Tu: %lf  Tlib: %lf\n", #f, r, f2 - f1, fl2 - fl1);   \
  } while (0)

/* Compilar con -O2 */

static double a[M][N];
static double b[M][N + RELLENO]; /* aplica aquí el rellenado */

void myGetTime (double *t, double *tlib) {
  struct rusage tmpru;
  getrusage(RUSAGE_SELF, &tmpru);
  *t = tmpru.ru_utime.tv_sec + (tmpru.ru_utime.tv_usec / 1000000.0);
  *tlib = tmpru.ru_stime.tv_sec + (tmpru.ru_stime.tv_usec / 1000000.0);
}

static void initData () {
  int i, j;
  for (i = 0; i < M; i++)
    for (j = 0; j < N; j++) {
      a[i][j] = i + j;
      b[i][j] = i + j;
    }
}

double original () {
  double t = 0.0;
  int i, j, k;
  for (k = 0; k < NUM_REPS; k++)
    for (j = 0; j < N; j++)
      for (i = 0; i < M; i++) t += a[i][j];
  return t;
}

/* Mismo recorrido que original(), pero sobre b */
double optimizado () {
  double t = 0.0;
  int i, j, k;
  for (k = 0; k < NUM_REPS; k++)
    for (j = 0; j < N; j++)
      for (i = 0; i < M; i++) t += b[i][j];
  return t;
}



int main () {
#ifndef NOINIT
  initData();
#endif
  MIDE(original);
  MIDE(optimizado);
  return 0;
}
