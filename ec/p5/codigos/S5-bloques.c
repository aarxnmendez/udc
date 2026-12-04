#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>

#ifndef N
#define N 1000
#endif

/* Factor de bloqueo: dos bloques T x T de doubles deben caber en la caché
   (p. ej., con 32 KiB, T <= 45) */
#ifndef T
#define T 32
#endif

#ifndef NUM_REPS
#define NUM_REPS 1
#endif

#define min(a, b) (((a) < (b)) ? (a) : (b))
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

static double a[N][N], b[N][N], c[N][N];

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
      c[i][j] = 0.0;
      a[i][j] = i + j;
      b[i][j] = i * j;
    }
}

/* Devuelve la suma de c (para comprobar el resultado) y la pone a cero */
static double test_reset () {
  double t = 0.0;
  int i, j;
  for (i = 0; i < N; i++)
    for (j = 0; j < N; j++) {
      t += c[i][j];
      c[i][j] = 0.0;
    }
  return t;
}

double original () {
  int i, j, k, r;
  for (r = 0; r < NUM_REPS; r++)
    for (i = 0; i < N; i++)
      for (j = 0; j < N; j++) {
        double acum = c[i][j];
        for (k = 0; k < N; k++) acum += a[i][k] * b[k][j];
        c[i][j] = acum;
      }
  return test_reset();
}

double optimizado () {
  int i, j, k, jj, kk, r, jmax, kmax;
  for (r = 0; r < NUM_REPS; r++)
    for (jj = 0; jj < N; jj += T) {
      jmax = min(jj + T, N);
      for (kk = 0; kk < N; kk += T) {
        kmax = min(kk + T, N);
        for (i = 0; i < N; i++)
          for (j = jj; j < jmax; j++) {
            double acum = c[i][j];
            for (k = kk; k < kmax; k++) acum += a[i][k] * b[k][j];
            c[i][j] = acum;
          }
      }
    }
  return test_reset();
}



int main () {
#ifndef NOINIT
  initData();
#endif
  MIDE(original);
  MIDE(optimizado);
  return 0;
}
