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

#ifndef N
#define N 200000
#endif

#ifndef INDEXES
#define INDEXES 200000
#endif

#ifndef NUM_REPS
#define NUM_REPS 1
#endif

/* Array de estructuras (AoS): cada partícula ocupa 64 bytes */
struct particula {
  double x, y, z;    /* posición */
  double vx, vy, vz; /* velocidad */
  double m;          /* masa */
  double q;          /* carga */
};

/* Declara aquí la nueva distribución de los datos */
/* Estructura de arrays (SoA): cada partícula ocupa 64 bytes */
struct particulas {
  double x[N], y[N], z[N];    /* posición */
  double vx[N], vy[N], vz[N]; /* velocidad */
  double m[N];                /* masa */
  double q[N];                /* carga */
};

/* Compilar con -O2 */

static struct particula p[N];
static int vecino[INDEXES];

static struct particulas p2;

void myGetTime (double *t, double *tlib) {
  struct rusage tmpru;
  getrusage(RUSAGE_SELF, &tmpru);
  *t = tmpru.ru_utime.tv_sec + (tmpru.ru_utime.tv_usec / 1000000.0);
  *tlib = tmpru.ru_stime.tv_sec + (tmpru.ru_stime.tv_usec / 1000000.0);
}

static void initData () {
  int i;
  for (i = 0; i < N; i++) {
    p[i].x = i;
    p[i].y = 2.0 * i;
    p[i].z = 3.0 * i;
    p[i].vx = 1.0;
    p[i].vy = 0.5;
    p[i].vz = 0.25;
    p[i].m = 1.0 + (i % 7);
    p[i].q = (i % 2) ? 1.0 : -1.0;

    /* Inicializa aquí también la nueva distribución, con los mismos valores */
    p2.x[i] = i;
    p2.y[i] = 2.0 * i;
    p2.z[i] = 3.0 * i;
    p2.vx[i] = 1.0;
    p2.vy[i] = 0.5;
    p2.vz[i] = 0.25;
    p2.m[i] = 1.0 + (i % 7);
    p2.q[i] = (i % 2) ? 1.0 : -1.0;
  }
}

/* Bucle A: masa total (recorre todas las partículas, usa un solo campo) */
double masa_original () {
  double masa = 0.0;
  int i, k;
  for (k = 0; k < NUM_REPS; k++) {
    masa = 0.0;
    for (i = 0; i < N; i++) masa += p[i].m;
  }
  return masa;
}

/* Bucle B: posiciones de vecinos (acceso indirecto, usa x, y, z juntos) */
double vecinos_original () {
  double dist = 0.0;
  int i, k;
  for (k = 0; k < NUM_REPS; k++) {
    dist = 0.0;
    for (i = 0; i < INDEXES; i++)
      dist += p[vecino[i]].x * p[vecino[i]].x +
              p[vecino[i]].y * p[vecino[i]].y + p[vecino[i]].z * p[vecino[i]].z;
  }
  return dist;
}

double masa_optimizado () {
  double masa = 0.0;
  int i, k;
  for (k = 0; k < NUM_REPS; k++) {
    masa = 0.0;
    for (i = 0; i < N; i++) masa += p2.m[i];
  }

  return masa;
}

double vecinos_optimizado () {
  double dist = 0.0;
  int i, k;
  for (k = 0; k < NUM_REPS; k++) {
    dist = 0.0;
    for (i = 0; i < INDEXES; i++)
      dist += p2.x[vecino[i]] * p2.x[vecino[i]] +
              p2.y[vecino[i]] * p2.y[vecino[i]] +
              p2.z[vecino[i]] * p2.z[vecino[i]];
  }
  return dist;
}



int main () {
  int i;

  srandom(4 + 8 + 15 + 16 + 23 + 42);
  for (i = 0; i < INDEXES; i++) vecino[i] = random() % N;

#ifndef NOINIT
  initData();
#endif
  MIDE(masa_original);
  MIDE(vecinos_original);
  MIDE(masa_optimizado);
  MIDE(vecinos_optimizado);
  return 0;
}
