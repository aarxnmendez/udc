#include <math.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>

typedef void (*Alg)(int v[], int size, int umbral);
typedef double (*Cota)(double);
typedef enum { ASC, DESC, RAND } Mode;

typedef struct {
  Alg run;
  const char *name;
  int k;
  int umbral;
  int *n;
  int sizeN;
  Mode mode;
  Cota f, g, h;
  const char *fn, *gn, *hn;
} AlgInfo;

// Cotas inserción, vector ascendente ( O(n) )
double f1 (double n) { return pow(n, 0.8); } // Cota subestimada
double g1 (double n) { return n; }           // Cota ajustada
double h1 (double n) { return pow(n, 1.2); } // Cota sobreestimada

// Cotas inserción, vector descendente o aleatorio ( O(n^2) )
double f2 (double n) { return pow(n, 1.8); } // Cota subestimada
double g2 (double n) { return pow(n, 2); }   // Cota ajustada
double h2 (double n) { return pow(n, 2.2); } // Cota sobreestimada

// Cotas fusión ( O(n log n) )
double f3 (double n) { return n; }                  // Cota subestimada
double g3 (double n) { return n * log(n); }         // Cota ajustada
double h3 (double n) { return n * pow(log(n), 2); } // Cota sobreestimada

// Obtiene la hora actual en microsegundos
double microsegundos () {
  struct timeval t;
  if (gettimeofday(&t, NULL) < 0) return 0.0;
  return (t.tv_usec + t.tv_sec * 1000000.0);
}

// Función auxiliar para generar un vector de tamaño n
void generate (int v[], int n, Mode mode) {

  int i, m;

  switch (mode) {
  case ASC:
    for (i = 0; i < n; i++) v[i] = i;
    break;

  case DESC:
    for (i = 0; i < n; i++) v[i] = n - 1 - i;
    break;

  case RAND:
    m = 2 * n + 1;
    for (i = 0; i < n; i++) v[i] = (rand() % m) - n;
    break;
  }
}

// Reserva un vector de n enteros y termina el programa si no hay memoria
int *createVector (int n) {
  int *v = malloc(n * sizeof(int));
  if (v == NULL) {
    fprintf(stderr, "Error: no hay memoria para un vector de %d\n", n);
    exit(EXIT_FAILURE);
  }
  return v;
}

// Función auxiliar para la ejecución del algoritmo
void ordenacionInsercionAux (int v[], int left, int right) {

  int x, i, j;

  for (i = left + 1; i <= right; i++) {

    x = v[i];
    j = i - 1;

    while (j >= left && v[j] > x) {
      v[j + 1] = v[j];
      j = j - 1;
    }

    v[j + 1] = x;
  }
}

// Algoritmo de ordenación por inserción
void ordenacionInsercion (int v[], int tam) {
  ordenacionInsercionAux(v, 0, tam - 1);
}

// Adaptador de la inserción al tipo Alg (umbral no se usa)
void insercion (int v[], int tam, int umbral) {
  (void) umbral;
  ordenacionInsercion(v, tam);
}

// Función auxiliar para fusionar
void fusionar (int v[], int izq, int medio, int der, int aux[]) {

  int i = izq, j = medio + 1, k = izq;

  while (i <= medio && j <= der) {
    if (v[i] <= v[j]) aux[k++] = v[i++];
    else aux[k++] = v[j++];
  }

  while (i <= medio) aux[k++] = v[i++];
  while (j <= der) aux[k++] = v[j++];

  for (i = izq; i <= der; i++) v[i] = aux[i];
}

// Función auxiliar para la ejecución del algoritmo
void ordenacionFusionHibridaAux (
  int v[], int izq, int der, int aux[], int umbral
) {
  int medio;

  if (izq < der) {
    if (der - izq + 1 <= umbral) {
      ordenacionInsercionAux(v, izq, der);
    } else {
      medio = izq + (der - izq) / 2;
      ordenacionFusionHibridaAux(v, izq, medio, aux, umbral);
      ordenacionFusionHibridaAux(v, medio + 1, der, aux, umbral);
      fusionar(v, izq, medio, der, aux);
    }
  }
}

// Algoritmo de ordenación por fusión híbrida
void ordenacionFusionHibrida (int v[], int tam, int umbral) {
  int *aux = createVector(tam);
  ordenacionFusionHibridaAux(v, 0, tam - 1, aux, umbral);
  free(aux);
}

// Función auxiliar para imprimir un carácter c, n veces
void printTimes (char c, int n) {
  int i;
  for (i = 0; i < n; i++) printf("%c", c);
}

// Función auxiliar para imprimir un vector
void printVector (int v[], int size, int width) {
  int i;
  for (i = 0; i < size; i++) printf("%*d ", width, v[i]);
}

// Caracteres visibles de una cadena UTF-8 (las tildes ocupan 2 bytes)
int visibleLength (const char *s) {
  int len = 0;
  while (*s) {
    if ((*s & 0xC0) != 0x80) len++;
    s++;
  }
  return len;
}

// Impresión de un título centrado al ancho de las tablas (76)
void printTitle (const char *title) {
  int pad = 76 - visibleLength(title) - 2;
  printf("\n");
  printTimes('=', pad / 2);
  printf(" %s ", title);
  printTimes('=', pad - pad / 2);
  printf("\n\n");
}

// Impresión cabecera de la tabla de tiempos
void printHeader (AlgInfo alg) {
  printTitle(alg.name);
  printf("%8s %13s  %15s %16s %19s\n", "n", "t(n)", alg.fn, alg.gn, alg.hn);
  printTimes('-', 76);
  printf("\n");
}

// Impresión pie de la tabla de tiempos (la nota solo si hay filas con *)
void printFooter (AlgInfo alg, int marked) {
  printTimes('-', 76);
  printf("\n");
  if (marked) printf("*: tiempo promedio de %d ejecuciones", alg.k);
  printf("\n\n");
}

// Comprueba si un vector está ordenado de forma ascendente
int isOrdered (int v[], int size) {
  int i;
  for (i = 1; i < size; i++)
    if (v[i - 1] > v[i]) return 0;
  return 1;
}

// Impresión del test de un vector: original -> ordenado y validación
void testVector (Alg alg, int umbral, Mode mode, int size, int width) {

  int v[size];

  generate(v, size, mode);
  printVector(v, size, width);
  printf("   ->   ");
  alg(v, size, umbral);
  printVector(v, size, width);
  if (isOrdered(v, size)) printf("  -->  ordenado\n");
  else printf("  -->  NO ordenado\n");
}

// Impresión test de un algoritmo con vectores distintos
void testAlg (
  Alg alg, int umbral, const char *name, int numRandVectors,
  int numDescVectors, int size
) {

  int i;

  printf("\nOrdenación por %s con inicialización aleatoria\n", name);
  printTimes('-', 77);
  printf("\n");
  for (i = 0; i < numRandVectors; i++) testVector(alg, umbral, RAND, size, 2);
  printTimes('-', 77);
  printf("\n");

  printf("\nOrdenación por %s con inicialización descendente\n", name);
  printTimes('-', 59);
  printf("\n");
  for (i = 0; i < numDescVectors; i++) testVector(alg, umbral, DESC, size, 1);
  printTimes('-', 59);
  printf("\n");
}

// Impresión test de validación de todos los algoritmos
void test (int numRandVectors, int numDescVectors, int size) {

  printTitle("TEST DE VALIDACIÓN");
  testAlg(insercion, 0, "inserción", numRandVectors, numDescVectors, size);
  testAlg(ordenacionFusionHibrida,
    1, "fusión (umbral 1)", numRandVectors, numDescVectors, size
  );
  // Umbral 3 solo para el test: con vectores de 9 elementos mezcla fusión e
  // inserción (con umbral 20 o 200 se ordenaría todo por inserción)
  testAlg(ordenacionFusionHibrida,
    3, "fusión (umbral 3)", numRandVectors, numDescVectors, size
  );
}

// Tiempo de una ejecución del algoritmo con un vector de tamaño n. Si loop
// está activo, se promedian k ejecuciones y se resta lo que tarda generate
double measure (AlgInfo alg, int n, int loop) {

  int i;
  double t, t1, t2, t3;
  int *v = createVector(n);

  if (!loop) {

    generate(v, n, alg.mode);
    t1 = microsegundos();
    alg.run(v, n, alg.umbral);
    t2 = microsegundos();
    t = t2 - t1;

  } else {

    t1 = microsegundos();
    for (i = 0; i < alg.k; i++) {
      generate(v, n, alg.mode);
      alg.run(v, n, alg.umbral);
    }
    t2 = microsegundos();
    t3 = t2 - t1;

    t1 = microsegundos();
    for (i = 0; i < alg.k; i++) generate(v, n, alg.mode);
    t2 = microsegundos();
    t = (t3 - (t2 - t1)) / alg.k;
  }

  free(v);
  return t;
}

// Impresión de la tabla de tiempos de un algoritmo con sus tres cotas
void timeTable (AlgInfo alg) {

  char mark;
  int i, n, marked = 0;
  double t;

  printHeader(alg); // Impresión de cabecera

  // Calentamiento de la CPU para obtener una primera medida más estable
  measure(alg, alg.n[0], 1);

  for (i = 0; i < alg.sizeN; i++) {

    mark = ' ';
    n = alg.n[i];

    // Cálculo de tiempo en la n correspondiente
    t = measure(alg, n, 0);

    // Cuando el tiempo no supera el umbral de 500 microsegundos, se calcula el
    // promedio de tiempo después de k iteraciones del algoritmo
    if (t < 500) {
      t = measure(alg, n, 1);
      mark = '*'; // Marca individual por línea
      marked = 1; // Interruptor que se activa con una sola marca individual y
                  // que indica en el footer el significado de la marca y la k
                  // empleada
    }

    // Impresión de la línea correspondiente a n[i]
    printf("%8d %13.3f%c %15.8f %16.8f %19.8f\n",
      n, t, mark, t / alg.f(n), t / alg.g(n), t / alg.h(n)
    );
  }

  printFooter(alg, marked); // Impresión del pie
}

// Tablas de la inserción para los tres tipos de vector
void insertionTimeTable (void) {

  int i;
  int n[] = {1000, 2000, 4000, 8000, 16000, 32000};
  int sizeN = sizeof(n) / sizeof(n[0]);

  Mode modes[] = {ASC, DESC, RAND};
  const char *names[] = {
    "INSERCIÓN · ASCENDENTE", "INSERCIÓN · DESCENDENTE",
    "INSERCIÓN · ALEATORIO"
  };
  int ks[] = {10000, 1000, 1000};
  Cota fs[] = {f1, f2, f2}, gs[] = {g1, g2, g2}, hs[] = {h1, h2, h2};
  const char *fns[] = {"t(n)/n^0.8", "t(n)/n^1.8", "t(n)/n^1.8"};
  const char *gns[] = {"t(n)/n", "t(n)/n^2", "t(n)/n^2"};
  const char *hns[] = {"t(n)/n^1.2", "t(n)/n^2.2", "t(n)/n^2.2"};
  AlgInfo alg;

  for (i = 0; i < 3; i++) {
    alg = (AlgInfo) {insercion, // función del algoritmo
      names[i],                 // nombre de la tabla
      ks[i],                    // k
      0,                        // umbral (se ignora)
      n, sizeN,                 // n
      modes[i],                 // modo generar vector
      fs[i], gs[i], hs[i],      // cotas
      fns[i], gns[i], hns[i]};
    timeTable(alg);
  }
}

// Tablas de la fusión para los tres umbrales y los tres tipos de vector
void fusionTimeTable (void) {

  int i, j;
  int n[] = {
    1000, 2000, 4000, 8000, 16000, 32000, 64000, 128000, 256000, 512000
  };
  int sizeN = sizeof(n) / sizeof(n[0]);

  int umbrales[] = {1, 20, 200};
  Mode modes[] = {ASC, DESC, RAND};
  const char *modeNames[] = {"ASCENDENTE", "DESCENDENTE", "ALEATORIO"};
  char name[40];
  AlgInfo alg;

  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      sprintf(name, "FUSIÓN UMBRAL %d · %s", umbrales[i], modeNames[j]);
      alg = (AlgInfo) {ordenacionFusionHibrida, // función del algoritmo
        name,                                   // nombre de la tabla
        1000,                                   // k
        umbrales[i],                            // umbral
        n, sizeN,                               // n
        modes[j],                               // modo generar vector
        f3, g3, h3,                             // cotas
        "t(n)/n", "t(n)/(n*ln(n))", "t(n)/(n*ln^2(n))"};
      timeTable(alg);
    }
  }
}



int main (void) {
  srand(time(NULL)); // Inicializar la semilla
  test(3, 1, 9);     // Vectores aleatorios, vectores descendentes y tamaño
  insertionTimeTable();
  fusionTimeTable();
  printf("Todas las medidas de tiempo están en microsegundos (µs)\n");
  return 0;
}
