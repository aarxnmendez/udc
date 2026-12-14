#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/wait.h>

#include "memtools.h"

#define SIZE 2048
#define DUMP_LINE 20 // bytes per line in memdump

// Struct used to build the appropriate command
// to do the pmap on any supported os
static const struct {
  const char *cmd;
  const char *opt;
  const char *os;
} pmapTools[] = {
  {"pmap", NULL, "linux, solaris"},
  {"procstat", "vm", "FreeBSD"},
  {"procmap", NULL, "OpenBSD"},
  {"vmmap", "-interleave", "Mac-OS"},
};

// * From the help code
// Function to demonstrate how the stack moves down through the virtual memory
// addresses with an automatic array, while the static array stays at the same
// address on every call
void Recurse (int n) {
  char auto_array[SIZE];
  static char static_array[SIZE];
  printf("parametro:%3d(%p) array %p, arr estatico %p\n",
    n, &n, auto_array, static_array
  );
  if (n > 0) Recurse(n - 1);
}

// Text that isn't an address gives NULL
void *StrToPointer (char *s) {
  void *p = NULL;
  sscanf(s, "%p", &p);
  return p;
}

/*
 *
 *
 *      -------------------------
 *         I-O, READ AND WRITE
 *      -------------------------
 *
 *
 */

// * From the help code
// Used on ReadFileName, does the syscalls like open, read or close to get the
// bytes from the file and dump them on the given address
static ssize_t ReadFile (char *f, void *p, size_t cont) {

  struct stat s;
  ssize_t n;
  int df, aux;

  if (stat(f, &s) == -1 || (df = open(f, O_RDONLY)) == -1) return -1;
  if (cont == (size_t) -1) cont = s.st_size;
  if ((n = read(df, p, cont)) == -1) {
    aux = errno;
    close(df);
    errno = aux;
    return -1;
  }

  close(df);
  return n;
}

// * From the help code
// Used on WriteFileName, does the syscalls like open, write or close to
// introduce the bytes from the pointer on the file. Without the overwrite flag
// an existing file is not replaced, so its content is not lost
static ssize_t WriteFile (char *f, void *p, size_t cont, int overwrite) {

  ssize_t n;
  int df, aux, flags = O_CREAT | O_EXCL | O_WRONLY;

  if (overwrite) flags = O_CREAT | O_WRONLY | O_TRUNC;
  if ((df = open(f, flags, 0777)) == -1) return -1;
  if ((n = write(df, p, cont)) == -1) {
    aux = errno;
    close(df);
    errno = aux;
    return -1;
  }

  close(df);
  return n;
}

static void ReadFileName (char *ar[]) {

  void *p;
  size_t cont = -1;
  ssize_t n;

  // Validate arguments
  if (ar[0] == NULL || ar[1] == NULL) {
    printf("faltan parametros\n");
    return;
  }

  // Transform the address coming from the args, and optionally the cont
  p = StrToPointer(ar[1]);
  if (ar[2] != NULL) cont = (size_t) atoll(ar[2]);

  // Calls the ReadFile function to do the syscalls with the given data
  if ((n = ReadFile(ar[0], p, cont)) == -1) perror("Imposible leer fichero");
  else printf("leidos %lld bytes de %s en %p\n", (long long) n, ar[0], p);
}

static void ReadFileDescriptor (char *tr[]) {

  int fd;
  void *p;
  size_t cont;
  ssize_t n;

  // Validate arguments
  if (tr[0] == NULL || tr[1] == NULL || tr[2] == NULL) {
    printf("Parametros incorrectos\n");
    return;
  }

  // Transform the fd, the address and the cont
  fd = atoi(tr[0]);
  p = StrToPointer(tr[1]);
  cont = (size_t) atoll(tr[2]);

  // Direct syscall to read, gets the bytes from the fd and
  // writes them directly into the given address
  if ((n = read(fd, p, cont)) == -1)
    printf("Error al leer del descriptor %d a la direccion %p: %s\n",
      fd, p, strerror(errno)
    );
  else
    printf("Leidos %zd bytes del descriptor %d en la direccion %p\n", n, fd, p);
}

static void WriteFileName (char *ar[]) {

  void *p;
  size_t cont;
  ssize_t n;
  int overwrite = 0;

  // Validate arguments
  if (ar[0] != NULL && !strcmp(ar[0], "-o")) { overwrite = 1; ar++; }
  if (ar[0] == NULL || ar[1] == NULL || ar[2] == NULL) {
    printf("faltan parametros\n");
    return;
  }

  // Transform the address and the cont coming from the args
  p = StrToPointer(ar[1]);
  cont = (size_t) atoll(ar[2]);

  // Calls the WriteFile function to do the syscalls with the given data
  if ((n = WriteFile(ar[0], p, cont, overwrite)) == -1)
    perror("Imposible escribir fichero");
  else printf("escritos %lld bytes en %s desde %p\n", (long long) n, ar[0], p);
}

static void WriteFileDescriptor (char *tr[]) {

  int df;
  void *p;
  size_t cont;
  ssize_t n;

  // Validate arguments
  if (tr[0] == NULL || tr[1] == NULL || tr[2] == NULL) {
    printf("Parametros incorrectos\n");
    return;
  }

  // Transform the fd, the address and the cont
  df = atoi(tr[0]);
  p = StrToPointer(tr[1]);
  cont = (size_t) atoll(tr[2]);

  // Direct syscall to write, dumps cont bytes from the address to the fd
  if ((n = write(df, p, cont)) == -1)
    printf("Error al escribir en el descriptor %d desde la direccion %p: %s\n",
      df, p, strerror(errno)
    );
  else
    printf("Escritos %zd bytes en el descriptor %d desde la direccion %p\n",
      n, df, p
    );
}

// Public function for any reading method, via file name or via fd
void Read (char *args[], IOSource src) {
  if (src == IO_NAME) ReadFileName(args);
  else ReadFileDescriptor(args);
}

// Public function for any writing method, via file name or via fd
void Write (char *args[], IOSource src) {
  if (src == IO_NAME) WriteFileName(args);
  else WriteFileDescriptor(args);
}

/*
 *
 *
 *      -------------------------
 *         MEMFILL AND MEMDUMP
 *      -------------------------
 *
 *
 */

// Prints a byte as a readable character or special sequence
static void PrintByteChar (unsigned char c) {
  if (c == '\t') printf(" \\t");
  else if (c == '\n') printf(" \\n");
  else if (c == '\r') printf(" \\r");
  else if (isprint(c)) printf("%3c", c);
  else printf("   ");
}

// * From the help code
// Fills cont bytes starting at the p address with the given byte
static void MemFillAux (void *p, size_t cont, unsigned char byte) {
  unsigned char *arr = (unsigned char *) p;
  for (size_t i = 0; i < cont; i++) arr[i] = byte;
}

// Goes through every line of the p address (DUMP_LINE size each line) and
// prints those bytes as readable characters
static void MemDumpAux (void *p, size_t cont) {
  unsigned char *arr = (unsigned char *) p;
  size_t i, j, n;

  printf("Volcando %lu bytes desde la direccion %p\n", (unsigned long) cont, p);
  for (i = 0; i < cont; i += DUMP_LINE) {
    n = (cont - i < DUMP_LINE) ? cont - i : DUMP_LINE;

    // Prints the bytes as ascii readable chars
    printf("%p-> ", (void *) (arr + i));
    for (j = 0; j < n; j++) PrintByteChar(arr[i + j]);

    // Prints the bytes as hex
    printf("\n%p-> ", (void *) (arr + i));
    for (j = 0; j < n; j++) printf(" %02x", arr[i + j]);
    printf("\n");
  }
}

// Given an address, a counter and a byte, this function fills the mem
// segment that corresponds to that address with counter bytes of the given byte
void MemFill (char *tr[]) {

  void *p;
  size_t cont = 128;
  unsigned char byte = 'A';

  if (tr[0] == NULL) return;

  // Parse the address to p
  p = StrToPointer(tr[0]);

  if (tr[1] != NULL) {

    // Parse the counter
    cont = (size_t) strtoull(tr[1], NULL, 10);

    // Parse the given byte
    if (tr[2] != NULL) {
      if (tr[2][0] == '\'' && tr[2][1] != '\0' && tr[2][2] == '\'')
        byte = (unsigned char) tr[2][1];
      else byte = (unsigned char) strtol(tr[2], NULL, 0);
    }
  }

  printf("Llenando %lu bytes de memoria con el byte",
    (unsigned long) cont
  );
  PrintByteChar(byte);
  printf("(%02x) a partir de la direccion %p\n", byte, p);

  // Do the filling through the aux function
  MemFillAux(p, cont, byte);
}

// Given an address and a counter, prints the
// counter number of bytes as readable characters
void MemDump (char *tr[]) {

  void *p;
  size_t cont = 20;

  if (tr[0] == NULL) return;

  // Parse arguments
  p = StrToPointer(tr[0]);
  if (tr[1] != NULL) cont = (size_t) strtoull(tr[1], NULL, 10);

  MemDumpAux(p, cont);
}

/*
 *
 *
 *      -------------------------------
 *         MEMORY PRINTING FUNCTIONS
 *      -------------------------------
 *
 *
 */

// * Aux function
// Prints each line of PrintMemFuncs/PrintMemVars with its label and directions
static void PrintAddrRow (const char *label, void *a, void *b, void *c) {
  printf("%-18s%20p,%18p,%18p\n", label, a, b, c);
}

// Prints the addresses of three functions of the shell and three of the library
static void PrintMemFuncs (void) {
  PrintAddrRow("Funciones programa",
    (void *) MemFill, (void *) MemDump, (void *) Recurse
  );
  PrintAddrRow("Funciones libreria",
    (void *) printf, (void *) fgets, (void *) malloc
  );
}

// External variables for PrintMemVars
int ext1 = 1, ext2 = 2, ext3 = 3;
int extNotIni1, extNotIni2, extNotIni3;

// Prints the addresses of three automatic, three static and three external
// variables (initialized or not initialized)
static void PrintMemVars (void) {

  // Automatic variables
  int auto1 = 1, auto2 = 2, auto3;

  // Static variables
  static int static1 = 1, static2 = 2, static3 = 3;
  static int staticNotIni1, staticNotIni2, staticNotIni3;

  PrintAddrRow("Variables locales", &auto1, &auto2, &auto3);
  PrintAddrRow("Variables globales", &ext1, &ext2, &ext3);
  PrintAddrRow("Var (N.I.)globales", &extNotIni1, &extNotIni2, &extNotIni3);
  PrintAddrRow("Variables staticas", &static1, &static2, &static3);
  PrintAddrRow("Var (N.I.)staticas",
    &staticNotIni1, &staticNotIni2, &staticNotIni3
  );
}

// * From the help code
// Prints the pmap or equivalent in its os, which is stored in pmapTools struct
// The pmap or equivalent command gets executed on a child process via fork
static void PrintPmap (void) {

  pid_t pid;
  char pidStr[32];

  sprintf(pidStr, "%d", (int) getpid()); // Get the current pid as a str
  fflush(stdout);                        // Clean the current process output

  // Create a child process to replace by the pmap
  if ((pid = fork()) == -1) { perror("Imposible crear proceso"); return; }

  if (pid == 0) { // This is the child code, fork returns 0 to the
                  // child and the child pid to the father

    // Loop through every pmap command in pmapTools to cover all os
    for (size_t i = 0; i < sizeof(pmapTools) / sizeof(pmapTools[0]); i++) {
      char *argv[4];
      int n = 0;

      // Rebuild the command call
      argv[n++] = (char *) pmapTools[i].cmd;
      if (pmapTools[i].opt != NULL) argv[n++] = (char *) pmapTools[i].opt;
      argv[n++] = pidStr;
      argv[n] = NULL;

      // Execute the pmap command and check if this one worked
      execvp(argv[0], argv);
      fprintf(stderr,
        "cannot execute %s (%s): %s\n", pmapTools[i].cmd, pmapTools[i].os,
        strerror(errno)
      );
    }
    _exit(1); // _exit: don't flush the copy of the parent's stdio buffer
  }

  // Father code continues here, waiting for the other process to exit
  waitpid(pid, NULL, 0);
}

// Public function that works as a wrapper for the PrintMemFunc and PrintMemVars
// functions, and also for the PrintPmap function
void PrintMem (MemInfo info) {
  switch (info) {
  case MEM_VARS:
    PrintMemVars();
    break;
  case MEM_FUNCS:
    PrintMemFuncs();
    break;
  case MEM_PMAP:
    PrintPmap();
    break;
  }
}
