#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>

#ifndef N
#define N 1000
#endif

#ifndef NUM_REPS
#define NUM_REPS 1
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

static double a[N][N], b[N][N], c[N][N], d[N][N];

void myGetTime (double *t, double *tlib) {
  struct rusage tmpru;
  getrusage(RUSAGE_SELF, &tmpru);
  *t = tmpru.ru_utime.tv_sec + (tmpru.ru_utime.tv_usec / 1000000.0);
  *tlib = tmpru.ru_stime.tv_sec + (tmpru.ru_stime.tv_usec / 1000000.0);
}

static void initData () {
  int i, j;
  for (i = 0; i < N; i++)
    for (j = 0; j < N; j++) {
      a[i][j] = 0.0;
      b[i][j] = (double) (i + j);
      c[i][j] = (double) (i * j);
      d[i][j] = 0.0;
    }
}

double original () {
  double t = 0.0;
  int i, j, k;
  for (k = 0; k < NUM_REPS; k++) {
    for (i = 0; i < N; i++)
      for (j = 0; j < N; j++) {
        a[i][j] = b[i][j] / 4.0 * c[i][j];
        t += a[i][j];
      }
    for (i = 0; i < N; i++)
      for (j = 0; j < N; j++) {
        d[i][j] = a[i][j] + c[i][j];
        t += d[i][j];
      }
  }
  return t;
}

double optimizado () {
  double t = 0.0;
  int i, j, k;
  for (k = 0; k < NUM_REPS; k++) {
    for (i = 0; i < N; i++)
      for (j = 0; j < N; j++) {
        a[i][j] = b[i][j] / 4.0 * c[i][j];
        t += a[i][j];
        d[i][j] = a[i][j] + c[i][j];
        t += d[i][j];
      }
  }
  return t;
}



int main () {
#ifndef NOINIT
  initData();
#endif
  MIDE(original);
#ifndef NOINIT
  initData();
#endif
  MIDE(optimizado);
  return 0;
}
