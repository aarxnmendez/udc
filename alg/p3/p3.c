#include <math.h>
#include <time.h>
#include <stdio.h>
#include <limits.h>
#include <stdlib.h>
#include <sys/time.h>

#define INFINITO INT_MAX
#define PESO_MAX 1000

typedef int **matriz;
typedef double (*Cota)(double);
typedef enum { DENSE, SPARSE } GraphType;

typedef struct {
  const char *name;
  GraphType type;
  int k;
  int *n;
  int sizeN;
  Cota f, g, h;
  const char *fn, *gn, *hn;
} AlgInfo;

typedef struct nodo {
  int vertice;
  int peso;
  struct nodo *sig;
} nodo;

typedef struct {
  int u, v, peso;
} arista;

typedef struct {
  int ultimo;
  int tamMax;
  arista *vector;
} monticulo;

typedef nodo **listas;

// Cotas Prim en grafos densos ( empírica ≈ n^1.96, teórica O(n^2 log n) )
double f1 (double n) { return pow(n, 1.8); }        // Cota subestimada
double g1 (double n) { return pow(n, 1.96); }       // Cota ajustada
double h1 (double n) { return pow(n, 2) * log(n); } // Cota sobreestimada

// Cotas Prim en grafos dispersos ( empírica ≈ n log^1.1 n, teórica n log n )
double f2 (double n) { return n; }                    // Cota subestimada
double g2 (double n) { return n * pow(log(n), 1.1); } // Cota ajustada
double h2 (double n) { return n * pow(log(n), 2); }   // Cota sobreestimada

// ** Función dada
// Obtiene la hora actual en microsegundos
double microsegundos (void) {
  struct timeval t;
  if (gettimeofday(&t, NULL) < 0) return 0.0;
  return (t.tv_usec + t.tv_sec * 1000000.0);
}

// ** Función dada
// Inicializa un montículo vacío con capacidad tamMax
void inicializarMonticulo (monticulo *m, int tamMax) {
  m->ultimo = -1;
  m->tamMax = tamMax;
  m->vector = malloc(tamMax * sizeof(arista));
  if (m->vector == NULL) {
    fprintf(stderr, "Error: sin memoria para el montículo\n");
    exit(EXIT_FAILURE);
  }
}

// ** Función dada
// Libera la memoria interna del montículo
void liberarMonticulo (monticulo *m) {
  free(m->vector);
  m->vector = NULL;
  m->ultimo = -1;
}

// ** Función dada
// Comprueba si el montículo está vacío
int monticuloVacio (monticulo *m) { return m->ultimo == -1; }

// ** Función dada
// Intercambia dos aristas del montículo
static void intercambiar (arista *a, arista *b) {
  arista tmp = *a;
  *a = *b;
  *b = tmp;
}

// ** Función dada
// Flota el elemento en la posición i hasta restaurar el orden de mínimos
static void flotar (monticulo *m, int i) {
  while (i > 0 && m->vector[(i - 1) / 2].peso > m->vector[i].peso) {
    intercambiar(&m->vector[(i - 1) / 2], &m->vector[i]);
    i = (i - 1) / 2;
  }
}

// ** Función pedida
// Hunde el elemento en la posición i en un montículo de mínimos (base 0)
static void hundir (monticulo *m, int i) {
  int izq, der, j;

  do {
    izq = 2 * i + 1;
    der = 2 * i + 2;
    j = i;
    if (der <= m->ultimo && m->vector[der].peso < m->vector[i].peso) i = der;
    if (izq <= m->ultimo && m->vector[izq].peso < m->vector[i].peso) i = izq;
    if (j != i) intercambiar(&m->vector[j], &m->vector[i]);
  } while (j != i);
}

// ** Función dada
// Inserta una arista en el montículo
void insertar (arista x, monticulo *m) {
  if (m->ultimo == m->tamMax - 1) {
    fprintf(stderr, "Error: montículo lleno\n");
    exit(EXIT_FAILURE);
  }
  m->ultimo++;
  m->vector[m->ultimo] = x;
  flotar(m, m->ultimo);
}

// ** Función dada
// Extrae y devuelve la arista de menor peso del montículo
arista eliminarMin (monticulo *m) {
  arista x;

  if (monticuloVacio(m)) {
    fprintf(stderr, "Error: montículo vacío\n");
    exit(EXIT_FAILURE);
  }
  x = m->vector[0];
  m->vector[0] = m->vector[m->ultimo];
  m->ultimo--;
  if (m->ultimo >= 0) hundir(m, 0);
  return x;
}

// ** Función dada
// Reserva una matriz cuadrada de n x n enteros
matriz crearMatriz (int n) {
  int i, j;
  matriz aux;

  if ((aux = malloc(n * sizeof(int *))) == NULL) return NULL;
  for (i = 0; i < n; i++) {
    if ((aux[i] = malloc(n * sizeof(int))) == NULL) {
      for (j = 0; j < i; j++) free(aux[j]);
      free(aux);
      return NULL;
    }
  }
  return aux;
}

// ** Función dada
// Libera una matriz cuadrada de n x n enteros
void liberarMatriz (matriz m, int n) {
  int i;
  for (i = 0; i < n; i++) free(m[i]);
  free(m);
}

// ** Función dada
// Matriz de adyacencia de un grafo dado por su lista de aristas {u, v, peso}
void iniMatrizAristas (matriz m, int n, int numAristas, int aristas[][3]) {
  int i, j;

  for (i = 0; i < n; i++)
    for (j = 0; j < n; j++) m[i][j] = (i == j) ? 0 : INFINITO;
  for (i = 0; i < numAristas; i++)
    m[aristas[i][0]][aristas[i][1]] = m[aristas[i][1]][aristas[i][0]] =
      aristas[i][2];
}

// ** Función dada
// Grafo completo con pesos en [1..PESO_MAX]. Devuelve el nº de aristas
int iniGrafoDenso (matriz m, int n) {
  int i, j;

  for (i = 0; i < n; i++) {
    m[i][i] = 0;
    for (j = i + 1; j < n; j++) m[i][j] = m[j][i] = rand() % PESO_MAX + 1;
  }
  return n * (n - 1) / 2;
}

// ** Función dada
// Grafo conexo con k*n aristas: un árbol aleatorio más aristas aleatorias
int iniGrafoDisperso (matriz m, int n, int k) {
  int i, j, u, v, numAristas = 0, maxAristas = n * (n - 1) / 2;

  for (i = 0; i < n; i++)
    for (j = 0; j < n; j++) m[i][j] = (i == j) ? 0 : INFINITO;
  for (v = 1; v < n; v++) {
    u = rand() % v;
    m[u][v] = m[v][u] = rand() % PESO_MAX + 1;
    numAristas++;
  }
  if (k * n < maxAristas) maxAristas = k * n;
  while (numAristas < maxAristas) {
    u = rand() % n;
    v = rand() % n;
    if (u != v && m[u][v] == INFINITO) {
      m[u][v] = m[v][u] = rand() % PESO_MAX + 1;
      numAristas++;
    }
  }
  return numAristas;
}

// ** Función pedida
// Construye las listas de adyacencia a partir de la matriz de adyacencia
listas matrizAListas (matriz m, int n) {
  int i, j;
  nodo *nuevo;
  listas l = malloc(n * sizeof(nodo *));

  if (l == NULL) {
    fprintf(stderr, "Error: sin memoria para las listas\n");
    exit(EXIT_FAILURE);
  }
  for (i = 0; i < n; i++) {
    l[i] = NULL;
    for (j = n - 1; j >= 0; j--) {
      if (i != j && m[i][j] != INFINITO) {
        nuevo = malloc(sizeof(nodo));
        if (nuevo == NULL) {
          fprintf(stderr, "Error: sin memoria para un nodo\n");
          exit(EXIT_FAILURE);
        }
        nuevo->vertice = j;
        nuevo->peso = m[i][j];
        nuevo->sig = l[i];
        l[i] = nuevo;
      }
    }
  }
  return l;
}

// ** Función pedida
// Libera la memoria de las listas de adyacencia
void liberarListas (listas l, int n) {
  int i;
  nodo *aux, *sig;

  for (i = 0; i < n; i++) {
    aux = l[i];
    while (aux != NULL) {
      sig = aux->sig;
      free(aux);
      aux = sig;
    }
  }
  free(l);
}

// ** Función pedida
// Algoritmo de Prim con listas de adyacencia y montículo de mínimos
void primListas (listas l, int n, int numAristas, arista arbol[]) {
  int i, tam = 0;
  int *enB = malloc(n * sizeof(int));
  monticulo m;
  nodo *p;
  arista a, nueva;

  if (enB == NULL) {
    fprintf(stderr, "Error: sin memoria para enB\n");
    exit(EXIT_FAILURE);
  }
  inicializarMonticulo(&m, numAristas);
  for (i = 1; i < n; i++) enB[i] = 0;
  enB[0] = 1;
  for (p = l[0]; p != NULL; p = p->sig) {
    nueva = (arista) {0, p->vertice, p->peso};
    insertar(nueva, &m);
  }
  while (tam < n - 1) {
    a = eliminarMin(&m);
    if (!enB[a.v]) {
      enB[a.v] = 1;
      arbol[tam++] = a;
      for (p = l[a.v]; p != NULL; p = p->sig) {
        if (!enB[p->vertice]) {
          nueva = (arista) {a.v, p->vertice, p->peso};
          insertar(nueva, &m);
        }
      }
    }
  }
  liberarMonticulo(&m);
  free(enB);
}

// Función auxiliar para imprimir un carácter c, n veces
void printTimes (char c, int n) {
  int i;
  for (i = 0; i < n; i++) printf("%c", c);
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

// Validación de las operaciones del montículo por separado
void testHeap (void) {
  int i, ok = 1, prev = -1;
  int weights[] = {7, 2, 9, 1, 5, 3, 8, 2, 4, 6};
  int size = sizeof(weights) / sizeof(weights[0]);
  monticulo m;
  arista a;

  printf("Validación del montículo de mínimos\n");
  printTimes('-', 76);
  printf("\n");
  inicializarMonticulo(&m, size);
  printf("  Inicializado vacío : %s\n", monticuloVacio(&m) ? "sí" : "no");
  printf("  Insertados         :");
  for (i = 0; i < size; i++) {
    printf(" %d", weights[i]);
    a = (arista) {0, i, weights[i]};
    insertar(a, &m);
  }
  printf("\n  Extraídos (min)    :");
  while (!monticuloVacio(&m)) {
    a = eliminarMin(&m);
    printf(" %d", a.peso);
    if (a.peso < prev) ok = 0;
    prev = a.peso;
  }
  printf("\n  Vacío al finalizar : %s  -->  %s\n",
    monticuloVacio(&m) ? "sí" : "no",
    (ok && monticuloVacio(&m)) ? "correcto" : "ERROR"
  );
  printTimes('-', 76);
  printf("\n\n");
  liberarMonticulo(&m);
}

// Validación de Prim sobre un grafo dado por su lista de aristas
void testGraph (
  const char *name, int n, int numEdges, int edges[][3], int expected
) {
  int i, totalWeight = 0;
  matriz m = crearMatriz(n);
  listas l;
  arista *tree = malloc((n - 1) * sizeof(arista));

  if (m == NULL || tree == NULL) {
    fprintf(stderr, "Error: sin memoria en testGraph\n");
    exit(EXIT_FAILURE);
  }
  iniMatrizAristas(m, n, numEdges, edges);
  l = matrizAListas(m, n);
  liberarMatriz(m, n);
  primListas(l, n, numEdges, tree);
  printf("%s\n  Prim con listas y montículo:\n   ", name);
  for (i = 0; i < n - 1; i++) {
    printf(" (%d,%d,%d)", tree[i].u, tree[i].v, tree[i].peso);
    totalWeight += tree[i].peso;
  }
  printf("  peso: %d  -->  %s\n",
    totalWeight, (totalWeight == expected) ? "correcto" : "ERROR"
  );
  liberarListas(l, n);
  free(tree);
}

// Impresión del test de validación del montículo y de Prim
void test (void) {
  int e1[12][3] = {
    {0, 1, 1}, {1, 2, 2}, {3, 4, 3}, {5, 6, 3}, {0, 3, 4}, {1, 4, 4}, {3, 6, 4},
    {2, 4, 5}, {1, 3, 6}, {2, 5, 6}, {4, 6, 7}, {4, 5, 8}
  };
  int e2[10][3] = {
    {0, 1, 1}, {0, 2, 8}, {0, 3, 4}, {0, 4, 7}, {1, 2, 2}, {1, 3, 6}, {1, 4, 5},
    {2, 3, 9}, {2, 4, 5}, {3, 4, 3}
  };

  printTitle("TEST DE VALIDACIÓN");
  testHeap();
  testGraph("Ejemplo 1", 7, 12, e1, 17);
  testGraph("Ejemplo 2", 5, 10, e2, 10);
}

// Genera un grafo aleatorio en listas de adyacencia y devuelve numEdges
listas generateGraph (GraphType type, int n, int *numEdges) {
  matriz m = crearMatriz(n);
  listas l;

  if (m == NULL) {
    fprintf(stderr, "Error: sin memoria para matriz de %d\n", n);
    exit(EXIT_FAILURE);
  }
  if (type == DENSE) *numEdges = iniGrafoDenso(m, n);
  else *numEdges = iniGrafoDisperso(m, n, 4);
  l = matrizAListas(m, n);
  liberarMatriz(m, n);
  return l;
}

// Tiempo de una ejecución del algoritmo con un grafo de n vértices. Si loop
// está activo, promedia k grafos nuevos y resta la generación.
double measure (AlgInfo alg, int n, int loop) {

  int i, numEdges;
  double t, t1, t2, t3;
  listas l;
  arista *tree = malloc((n - 1) * sizeof(arista));

  if (tree == NULL) {
    fprintf(stderr, "Error: sin memoria para el árbol\n");
    exit(EXIT_FAILURE);
  }
  if (!loop) {
    l = generateGraph(alg.type, n, &numEdges);
    t1 = microsegundos();
    primListas(l, n, numEdges, tree);
    t2 = microsegundos();
    liberarListas(l, n);
    t = t2 - t1;
  } else {
    t1 = microsegundos();
    for (i = 0; i < alg.k; i++) {
      l = generateGraph(alg.type, n, &numEdges);
      primListas(l, n, numEdges, tree);
      liberarListas(l, n);
    }
    t2 = microsegundos();
    t3 = t2 - t1;
    t1 = microsegundos();
    for (i = 0; i < alg.k; i++) {
      l = generateGraph(alg.type, n, &numEdges);
      liberarListas(l, n);
    }
    t2 = microsegundos();
    t = (t3 - (t2 - t1)) / alg.k;
  }

  free(tree);
  return t;
}

// Impresión de la tabla de tiempos con sus tres cotas
void timeTable (AlgInfo alg) {
  char mark;
  int i, n, marked = 0;
  double t;

  printHeader(alg);
  measure(alg, alg.n[0], 1); // Calentamiento de la CPU
  for (i = 0; i < alg.sizeN; i++) {
    mark = ' ';
    n = alg.n[i];
    t = measure(alg, n, 0);
    if (t < 500) {
      t = measure(alg, n, 1);
      mark = '*';
      marked = 1;
    }
    printf("%8d %13.3f%c %15.8f %16.8f %19.8f\n",
      n, t, mark, t / alg.f(n), t / alg.g(n), t / alg.h(n)
    );
  }
  printFooter(alg, marked);
}



int main (void) {
  int nDense[] = {100, 200, 400, 800, 1600, 3200, 6400};
  int nSparse[] = {500, 1000, 2000, 4000, 8000, 16000, 32000};
  AlgInfo dense = {
    "PRIM · GRAFOS DENSOS", DENSE, 500, nDense,
    sizeof(nDense) / sizeof(nDense[0]), f1, g1, h1, "t(n)/n^1.8", "t(n)/n^1.96",
    "t(n)/(n^2*ln(n))"
  };
  AlgInfo sparse = {
    "PRIM · GRAFOS DISPERSOS", SPARSE, 500, nSparse,
    sizeof(nSparse) / sizeof(nSparse[0]), f2, g2, h2, "t(n)/n",
    "t(n)/(n*ln^1.1n)", "t(n)/(n*ln^2(n))"
  };

  srand(time(NULL));
  test();
  timeTable(dense);
  timeTable(sparse);
  printf("Todas las medidas de tiempo están en microsegundos (µs)\n");
  return 0;
}
