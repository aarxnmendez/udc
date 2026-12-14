#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>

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

#ifndef N
#define N 1000
#endif

#ifndef NUM_REPS
#define NUM_REPS 1
#endif

static double a[N][N];

void myGetTime (double *t, double *tlib) {
  struct rusage tmpru;
  getrusage(RUSAGE_SELF, &tmpru);
  *t = tmpru.ru_utime.tv_sec + (tmpru.ru_utime.tv_usec / 1000000.0);
  *tlib = tmpru.ru_stime.tv_sec + (tmpru.ru_stime.tv_usec / 1000000.0);
}

static void initData () {
  int i, j;
  for (i = 0; i < N; i++)
    for (j = 0; j < N; j++) a[i][j] = (double) (i + j);
}

double original () {
  double t = 0.0;
  int i, j, k;
  for (k = 0; k < NUM_REPS; k++) {
    t = 0.0;
    for (j = 0; j < N; j++)
      for (i = 0; i < N; i++) t += a[i][j];
  }
  return t;
}

double optimizado () {
  double t = 0.0;
  int i, j, k;
  for (k = 0; k < NUM_REPS; k++) {
    t = 0.0;
    for (i = 0; i < N; i++)
      for (j = 0; j < N; j++) t += a[i][j];
  }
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
