#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <sys/resource.h>

#ifndef N
#define N 200000
#endif

#ifndef INDEXES
#define INDEXES 20000
#endif

#ifndef NUM_REPS
#define NUM_REPS 1000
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

struct registro1 {
  double strength;
  char nombre[30];
  int tipo;
  float position[3];
  int indirs[6];
  double x, y, z;
};

/* Compilar con -O2 */

static struct registro1 a[N];
static int indireccion[INDEXES];

/* Declara aquí la nueva distribución de los datos */

void myGetTime (double *t, double *tlib) {
  struct rusage tmpru;
  getrusage(RUSAGE_SELF, &tmpru);
  *t = tmpru.ru_utime.tv_sec + (tmpru.ru_utime.tv_usec / 1000000.0);
  *tlib = tmpru.ru_stime.tv_sec + (tmpru.ru_stime.tv_usec / 1000000.0);
}

static void initData () {
  int i;
  for (i = 0; i < N; i++) {
    sprintf(a[i].nombre, "Particula %d", i);
    a[i].strength = (double) i;
    a[i].tipo = (i % 3);
    a[i].x = (double) (i & 0xfff);
    a[i].y = 5.0;
    a[i].position[2] = (float) (N - i) / 3.0f;
    a[i].indirs[2] = (i % 6);
    a[i].z = (double) (i + 1);
  }
  /* Inicializa aquí también la nueva distribución, con los mismos valores */
}

double original () {
  double tr = 0.0;
  int i, k;
  for (k = 0; k < NUM_REPS; k++)
    for (i = 0; i < INDEXES; i++)
      tr += a[indireccion[i]].strength * a[indireccion[i]].x;
  return tr / NUM_REPS;
}

double optimizado () {
  double tr = 0.0;
  /* Código optimizado */

  return tr / NUM_REPS;
}



int main () {
  int i;

  srandom(4 + 8 + 15 + 16 + 23 + 42);
  for (i = 0; i < INDEXES; i++) indireccion[i] = random() % N;

#ifndef NOINIT
  initData();
#endif
  MIDE(original);
  MIDE(optimizado);
  return 0;
}
