#include <time.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "list.h"
#include "path.h"
#include "files.h"
#include "memory.h"
#include "process.h"
#include "commands.h"
#include "memtools.h"
#include "proctools.h"

struct COMMAND C[] = {

  // P1 Commands
  {"exit", Cmd_end, "exit: Termina la ejecución del shell"},
  {"bye", Cmd_end, "bye: Termina la ejecución del shell"},
  {"date", Cmd_date, "date: [-d | -t]\tMuestra la fecha y/o la hora actual"},
  {"pid", Cmd_pid, "pid: [-p]\tMuestra el pid del shell o de su proceso padre"},
  {"authors", Cmd_authors,
    "authors: [-n | -l]\tMuestra los nombres y/o logins de los autores"},
  {"sysinfo", Cmd_sysinfo,
    "sysinfo: \tMuestra informacion de la maquina donde corre el shell"},
  {"help", Cmd_help, "help: [cmd]\tMuestra ayuda sobre los comandos"},
  {"chdir", Cmd_chdir,
    "chdir: [dir]\tCambia (o muestra) el directorio actual del shell"},
  {"open", Cmd_open,
    "open: test m1 m2...\n\nAbre el fichero test y lo añade a la lista de "
    "ficheros abiertos del shell.\n"
    "m1, m2,... es el modo de apertura (or bit a bit de los siguientes):\n\n"
    "\tcr: O_CREAT\n"
    "\tap: O_APPEND\n"
    "\tex: O_EXCL\n"
    "\tro: O_RDONLY\n"
    "\trw: O_RDWR\n"
    "\two: O_WRONLY\n"
    "\ttr: O_TRUNC"},
  {"close", Cmd_close,
    "close: df [-f]\tCierra el descriptor df y lo elimina de la lista de "
    "ficheros abiertos\n\t-f: cierra el descriptor aunque corresponda a un "
    "mapeo activo"},
  {"listopen", Cmd_listopen,
    "listopen: [n]\tLista los ficheros abiertos (los n primeros) del shell"},
  {"dup", Cmd_dup,
    "dup: df Duplica el descriptor de fichero df y anade una nueva entrada a "
    "la lista ficheros abiertos"},
  {"lseek", Cmd_lseek,
    "lseek: df off ref\n\nPosiciona el offset en df en off. ref es la "
    "referencia:\n"
    "\tSEEK_SET principio fichero\n"
    "\tSEEK_CUR posicion actual\n"
    "\tSEEK_END final del fichero"},
  {"readstr", Cmd_readstr,
    "readstr: df cont\tLee cont bytes del fichero con descriptor df y los "
    "muestra en pantalla"},
  {"writestr", Cmd_writestr,
    "writestr: df string\tEscribe el string string en el fichero descrito por "
    "df"},
  {"makefile", Cmd_makefile,
    "makefile: [name]\tCrea un fichero de nombre name"},
  {"makedir", Cmd_makedir,
    "makedir: [name]\tCrea un directorio de nombre name"},
  {"delete", Cmd_delete,
    "delete: [name1 name2 ..]\tBorra ficheros o directorios vacios"},
  {"deltree", Cmd_deltree,
    "deltree: [name1 name2 ..]\tBorra ficheros o directorios no vacios "
    "recursivamente"},
  {"listfile", Cmd_listfile,
    "listfile: [-long][-link][-acc] name1 name2 ... \tlista ficheros;\n"
    "\t-long: listado largo\n"
    "\t-acc: acesstime\n"
    "\t-link: si es enlace simbolico, el path contenido"},
  {"list", Cmd_list,
    "list: [-reca] [-recb] [-hid][-long][-link][-acc] n1 n2 .. lista "
    "contenidos de directorios\n"
    "\t-long: listado largo\n"
    "\t-hid: incluye los ficheros ocultos\n"
    "\t-recb: recursivo (antes)\n"
    "\t-reca: recursivo (despues)\n"
    "\t-acc: acesstime\n"
    "\t-link: si es enlace simbolico, el path contenido"},

  // Extra commands for easier shell navigation
  {"clear", Cmd_clear, "clear: \tLimpia la pantalla del shell"},
  {"l", Cmd_l, "l: \tAlias de list -long ."},
  {"cd", Cmd_cd, "cd: \tAlias de chdir"},

  // P2 Commands
  {"allocate", Cmd_allocate,
    "allocate: [-malloc|-shared|-createshared|-mmap] ...\tAsigna un bloque de "
    "memoria\n"
    "\t-malloc tam: asigna un bloque malloc de tamano tam\n"
    "\t-createshared cl tam: asigna (creando) el bloque de memoria compartida "
    "de clave cl y tamano tam\n"
    "\t-shared cl: asigna el bloque de memoria compartida (ya existente) de "
    "clave cl\n"
    "\t-mmap fich perm: mapea el fichero fich, perm son los permisos\n"
    "\tSin parametros muestra la lista de bloques asignados (de cada tipo si "
    "se da la opcion)"},
  {"deallocate", Cmd_deallocate,
    "deallocate: [-malloc|-shared|-delkey|-mmap|addr] ...\tDesasigna un bloque "
    "de memoria\n"
    "\t-malloc tam: desasigna el bloque malloc de tamano tam\n"
    "\t-shared cl: desasigna (desmapea) el bloque de memoria compartida de "
    "clave cl\n"
    "\t-delkey cl: elimina del sistema (sin desmapear) la clave de memoria cl\n"
    "\t-mmap fich: desmapea el fichero mapeado fich\n"
    "\taddr: desasigna el bloque de memoria en la direccion addr\n"
    "\tSin parametros muestra la lista de bloques asignados"},
  {"memory", Cmd_memory,
    "memory: [-blocks|-funcs|-vars|-all|-pmap]\tMuestra detalles de la "
    "memoria del proceso\n"
    "\t\t-blocks: los bloques de memoria asignados\n"
    "\t\t-funcs: las direcciones de las funciones\n"
    "\t\t-vars: las direcciones de las variables\n"
    "\t\t-all: todo\n"
    "\t\t-pmap: muestra la salida del comando pmap (o similar)"},
  {"i-o", Cmd_io,
    "i-o: [read|write] [-o] fich addr cont\tEntrada/salida directa entre "
    "ficheros y memoria\n"
    "\tread fich addr cont: lee cont bytes desde fich a addr (sin cont, el "
    "fichero entero)\n"
    "\twrite [-o] fich addr cont: escribe cont bytes desde addr a fich, -o "
    "para sobreescribir\n"
    "\taddr es una direccion de memoria (en hexadecimal)"},
  {"read", Cmd_read,
    "read: df addr cont\tTransfiere cont bytes del fichero descrito por df a "
    "la direccion addr"},
  {"write", Cmd_write,
    "write: df addr cont\tTransfiere cont bytes desde la direccion addr al "
    "fichero descrito por df"},
  {"memfill", Cmd_memfill,
    "memfill: addr cont byte\tLlena cont bytes de memoria a partir de addr "
    "con byte\n"
    "\t\tbyte es un numero (decimal, 0x hexadecimal, 0 octal) o un caracter "
    "entre comillas simples ('A')\n"
    "\t\tPor defecto cont es 128 y byte es 'A'"},
  {"memdump", Cmd_memdump,
    "memdump: addr cont\tVuelca en pantalla cont bytes de memoria a partir de "
    "addr, en caracteres y en hexadecimal\n"
    "\t\tPor defecto cont es 20"},
  {"recurse", Cmd_recurse,
    "recurse: [n]\tInvoca a la funcion recursiva n veces"},

  // P3 Commands
  {"getuid", Cmd_getuid,
    "getuid: \tMuestra las credenciales del proceso que ejecuta el shell"},
  {"setuid", Cmd_setuid,
    "setuid: [-l] id\tCambia las credenciales del proceso que ejecuta el "
    "shell\n"
    "\tid: establece la credencial al valor numerico id\n"
    "\t-l id: establece la credencial a login id"},
  {"prio", Cmd_prio,
    "prio: [pid] [valor]\tMuestra o cambia la prioridad del proceso pid a "
    "valor"},
  {"path", Cmd_path,
    "path: [-add|-del|-clear|-path] ..\tManipula o muestra la ruta de "
    "busqueda del shell (path)\n"
    "\t-add dir: anade dir a la ruta de busqueda (equiv +dir)\n"
    "\t-del dir: elimina dir de la ruta de busqueda (equiv -dir)\n"
    "\t-clear: vacia la ruta de busqueda\n"
    "\t-path: importa el PATH en la ruta de busqueda"},
  {"showenv", Cmd_showenv,
    "showenv: [-environ|-addr]\tMuestra el entorno del proceso\n"
    "\t-environ: accede usando environ (en lugar del tercer arg de main)\n"
    "\t-addr: muestra el valor y donde se almacenan environ y el 3er arg "
    "main"},
  {"showvar", Cmd_showvar,
    "showvar: var\tMuestra el valor y las direcciones de la variable de "
    "entorno var"},
  {"changevar", Cmd_changevar,
    "changevar: [-a|-e|-p] var valor\tCambia el valor de una variable de "
    "entorno\n"
    "\t-a: accede por el tercer arg de main\n"
    "\t-e: accede mediante environ\n"
    "\t-p: accede mediante putenv"},
  {"fork", Cmd_fork,
    "fork: \tEl shell hace fork y queda en espera a que su hijo termine"},
  {"ejec", Cmd_ejec,
    "ejec: VAR1 VAR2 .. prog args ..\tEjecuta, sin crear proceso, prog con "
    "argumentos\n"
    "\ten un entorno que contiene solo las variables VAR1, VAR2..."},
  {"ejecpri", Cmd_ejecpri,
    "ejecpri: prio prog args ..\tEjecuta, sin crear proceso, prog con "
    "argumentos con la prioridad cambiada a prio"},
  {"pplano", Cmd_pplano,
    "pplano: prog args ..\tCrea un proceso que ejecuta en primer plano prog "
    "con argumentos"},
  {"pplanopri", Cmd_pplanopri,
    "pplanopri: prio prog args ..\tCrea un proceso que ejecuta en primer "
    "plano prog con argumentos con la prioridad cambiada a prio"},
  {"splano", Cmd_splano,
    "splano: prog args ..\tCrea un proceso que ejecuta en segundo plano prog "
    "con argumentos"},
  {"splanopri", Cmd_splanopri,
    "splanopri: prio prog args ..\tCrea un proceso que ejecuta en segundo "
    "plano prog con argumentos con la prioridad cambiada a prio"},
  {"jobs", Cmd_jobs, "jobs: \tLista los procesos en segundo plano"},
  {"deljobs", Cmd_deljobs,
    "deljobs: [-term][-sig]\tElimina los procesos de la lista procesos en "
    "segundo plano\n"
    "\t-term: los terminados\n"
    "\t-sig: los terminados por senal"},

  {NULL, NULL, NULL}};

// AUX FUNCTIONS

// Parses a string to a file descriptor (int), returns -1 if invalid
static int ParseFd (const char *s) {
  char *endptr;
  long v = strtol(s, &endptr, 10);
  if (endptr == s || *endptr != '\0' || v < 0 || v > INT_MAX) return -1;
  return (int) v;
}

static void ShowCurrentDir (void) {
  char dir[MAXNAME];
  if (getcwd(dir, MAXNAME) == NULL) {
    perror("Imposible obtener directorio");
  } else printf("%s\n", dir);
}

static const char *GetCommandHelp (const char *name) {
  for (int i = 0; C[i].name != NULL; i++)
    if (!strcmp(name, C[i].name)) return C[i].help;
  return NULL;
}

static void RemoveTree (const char *path) {

  struct stat st;
  if (lstat(path, &st) == -1) {
    printf("Imposible borrar %s: %s\n", path, strerror(errno));
    return;
  }

  // If it's not a directory, remove
  if (!S_ISDIR(st.st_mode)) {
    if (unlink(path) == -1)
      printf("Imposible borrar %s: %s\n", path, strerror(errno));
    return;
  }

  // Otherwise, open the directory
  DIR *dir = opendir(path);
  if (dir == NULL) {
    printf("Imposible abrir directorio %s: %s\n", path, strerror(errno));
    return;
  }

  struct dirent *entry;
  char child[MAXNAME];

  // For every entry in the directory, delete subdirs via recursive calls
  while ((entry = readdir(dir)) != NULL) {
    if (!strcmp(entry->d_name, ".") || !strcmp(entry->d_name, ".."))
      continue; // Avoid . and .. to prevent infinite loops
    snprintf(child, sizeof(child), "%s/%s", path, entry->d_name);
    RemoveTree(child); // Recursive call to remove subdirs
  }

  // After deleting all subdirs, delete current dir
  closedir(dir);
  if (rmdir(path) == -1)
    printf("Imposible borrar %s: %s\n", path, strerror(errno));
}

void FreeShell (void) {
  FreeBlocksList();
  FreeJobsList();
  FreeEnvStrings();
  ClearPath();
  FreeFiles();
}

// P1 Commands

void Cmd_end (char *args[]) {
  FreeShell();
  exit(0);
}

void Cmd_date (char *args[]) {

  char buf[64];
  time_t t = time(NULL);
  struct tm *tm = localtime(&t);

  // Format date according to the args
  if (args[0] == NULL) strftime(buf, sizeof(buf), "%H:%M:%S\n%d/%m/%Y", tm);
  else if (!strcmp(args[0], "-d")) strftime(buf, sizeof(buf), "%d/%m/%Y", tm);
  else if (!strcmp(args[0], "-t")) strftime(buf, sizeof(buf), "%H:%M:%S", tm);
  else return;

  printf("%s\n", buf);
}

void Cmd_pid (char *args[]) {
  if (args[0] != NULL && !strcmp(args[0], "-p"))
    printf("Pid del padre del shell: %d\n", (int) getppid());
  else printf("Pid de shell: %d\n", (int) getpid());
}

void Cmd_authors (char *args[]) {
  if (args[0] == NULL)
    printf("Autor 1: autor1@example.com\nAutor 2: "
      "autor2@example.com\n"
    );
  else if (!strcmp(args[0], "-l"))
    printf("autor1@example.com\nautor2@example.com\n");
  else if (!strcmp(args[0], "-n")) printf("Autor 1\nAutor 2\n");
}

void Cmd_sysinfo (char *args[]) {

  struct utsname u;

  if (uname(&u) == -1) perror("Imposible obtener informacion del sistema");
  else
    printf("%s (%s), OS: %s-%s-%s\n",
      u.nodename, u.machine, u.sysname, u.release, u.version
    );
}

void Cmd_help (char *args[]) {

  if (args[0] == NULL) {
    printf("Comandos disponibles:\n\n");
    printf("exit bye date pid authors sysinfo help chdir\n");
    printf("open close listopen dup lseek readstr writestr\n");
    printf("makefile makedir delete deltree listfile list clear l cd\n");
    printf("allocate deallocate i-o read write memory recurse memfill memdump\n"
    );
    printf("getuid setuid prio path showenv showvar changevar fork\n");
    printf("ejec ejecpri pplano pplanopri splano splanopri jobs deljobs\n");

  } else {
    const char *help = GetCommandHelp(args[0]);
    if (help != NULL) printf("%s\n", help);
    else printf("%s: no encontrado\n", args[0]);
  }
}

void Cmd_chdir (char *args[]) {
  if (args[0] == NULL) ShowCurrentDir();
  else if (chdir(args[0]) == -1) { perror("Imposible cambiar directorio"); }
}

void Cmd_open (char *args[]) {

  int flags = 0;
  int nargs = 0;

  // If there's no args, work as listopen, otherwise count how many args were
  // given
  if (args[nargs] == NULL) { ShowFileDescriptors(-1); return; }
  while (args[nargs] != NULL) nargs++;

  // Read the args and toggle the flags
  for (int i = 1; i < nargs; i++) {
    if (!strcmp(args[i], "cr")) flags |= O_CREAT;
    else if (!strcmp(args[i], "ex")) flags |= O_EXCL;
    else if (!strcmp(args[i], "ro")) flags |= O_RDONLY;
    else if (!strcmp(args[i], "wo")) flags |= O_WRONLY;
    else if (!strcmp(args[i], "rw")) flags |= O_RDWR;
    else if (!strcmp(args[i], "ap")) flags |= O_APPEND;
    else if (!strcmp(args[i], "tr")) flags |= O_TRUNC;
  }

  // Open the given file with the given flags and get a file descriptor
  int fd = open(args[0], flags, 0777);
  if (fd == -1) {
    perror("Imposible abrir fichero");
  }

  // Add the file descriptor to the open files list
  else if (AddNewFile(fd, args[0], flags) == -1) close(fd);
  else printf("Anadida entrada %d a la tabla ficheros abiertos\n", fd);
}

void Cmd_close (char *args[]) {
  if (args[0] == NULL) { ShowFileDescriptors(-1); return; }
  int fd = ParseFd(args[0]);
  if (fd == -1) { printf("Descriptor invalido: %s\n", args[0]); return; }

  // The descriptor of an active mapping is only closed with -f
  int force = args[1] != NULL && !strcmp(args[1], "-f");
  if (ReleaseMappedFd(fd, force) == -1) {
    printf("Descriptor %d corresponde a fichero mapeado. Usa -f para "
      "cerrarlo\n", fd
    );
    return;
  }

  if (close(fd) == -1) { perror("Imposible cerrar descriptor"); return; }
  RemoveFile(fd);
}

void Cmd_listopen (char *args[]) {
  ShowFileDescriptors((args[0] == NULL) ? -1 : atoi(args[0]));
}

void Cmd_dup (char *args[]) {
  if (args[0] == NULL) { ShowFileDescriptors(-1); return; }
  int fd = ParseFd(args[0]);
  if (fd == -1) { printf("Descriptor invalido: %s\n", args[0]); return; }
  int newfd = dup(fd);
  if (newfd == -1) { perror("Imposible duplicar descriptor"); return; }
  if (DuplicateFile(fd, newfd) == -1) close(newfd);
}

void Cmd_lseek (char *args[]) {

  if (args[0] == NULL || args[1] == NULL) {
    printf("Parametros incorrectos\n");
    return;
  }

  int fd = ParseFd(args[0]);
  if (fd == -1) { printf("Descriptor invalido: %s\n", args[0]); return; }
  long off = atol(args[1]);
  int initPos = SEEK_SET; // Default initPos at the first byte of the file

  if (args[2] != NULL) { // The reference position to seek from is optional
    if (!strcmp(args[2], "SEEK_SET")) initPos = SEEK_SET;
    else if (!strcmp(args[2], "SEEK_CUR")) initPos = SEEK_CUR;
    else if (!strcmp(args[2], "SEEK_END")) initPos = SEEK_END;
  }

  off_t result = lseek(fd, off, initPos);
  if (result == -1)
    printf("Error al intentar posicionar el descriptor %d en el offset  %ld: "
      "%s\n", fd, off, strerror(errno)
    );
  else printf("Descriptor %d posicionado en %lld\n", fd, (long long) result);
}

void Cmd_readstr (char *args[]) {

  if (args[0] == NULL || args[1] == NULL) {
    printf("Parametros incorrectos\n");
    return;
  }

  int fd = ParseFd(args[0]);
  if (fd == -1) { printf("Descriptor invalido: %s\n", args[0]); return; }
  long count = atol(args[1]);

  char *buf = (count < 0) ? NULL : malloc(count + 1);
  if (buf == NULL) {
    printf("Imposible asignar memoria para la lectura\n");
    return;
  }

  ssize_t n = read(fd, buf, count);
  if (n == -1) {
    printf("Error al intentar leer del descriptor %d: %s\n",
      fd, strerror(errno)
    );
    free(buf);
    return;
  }

  buf[n] = '\0';
  printf("Leidos %zd bytes del descriptor %d\n", n, fd);
  printf("%s\n", buf);
  free(buf);
}

void Cmd_writestr (char *args[]) {

  if (args[0] == NULL || args[1] == NULL) {
    printf("Parametros incorrectos\n");
    return;
  }

  int fd = ParseFd(args[0]);
  if (fd == -1) { printf("Descriptor invalido: %s\n", args[0]); return; }

  // Count str length, words are joined by a space and it ends with '\0'
  size_t len = 1;
  for (int i = 1; args[i] != NULL; i++) len += strlen(args[i]) + 1;

  char *str = malloc(len);
  if (str == NULL) {
    perror("Imposible asignar memoria");
    return;
  }

  // Read full str coming from different args and concat
  str[0] = '\0';
  for (int i = 1; args[i] != NULL; i++) {
    strcat(str, args[i]);
    if (args[i + 1] != NULL) strcat(str, " ");
  }

  ssize_t n = write(fd, str, strlen(str));
  if (n == -1)
    printf("Error intentar escribir %zu bytes en el descriptor %d: %s\n",
      strlen(str), fd, strerror(errno)
    );
  free(str);
}

void Cmd_makefile (char *args[]) {
  if (args[0] == NULL) { ShowCurrentDir(); return; }
  int fd = open(args[0], O_CREAT | O_EXCL, 0777);
  if (fd == -1) printf("Imposible crear %s: %s\n", args[0], strerror(errno));
  else close(fd);
}

void Cmd_makedir (char *args[]) {
  if (args[0] == NULL) { ShowCurrentDir(); return; }
  if (mkdir(args[0], 0777) == -1)
    printf("Imposible crear %s: %s\n", args[0], strerror(errno));
}

void Cmd_delete (char *args[]) {

  if (args[0] == NULL) ShowCurrentDir();

  for (int i = 0; args[i] != NULL; i++) {

    struct stat st;
    if (lstat(args[i], &st) == -1) {
      printf("Imposible borrar %s: %s\n", args[i], strerror(errno));
      continue;
    }

    // Check if is a file or a dir to do unlink or rmdir
    if (S_ISDIR(st.st_mode)) {
      if (rmdir(args[i]) == -1)
        printf("Imposible borrar %s: %s\n", args[i], strerror(errno));
    } else if (unlink(args[i]) == -1)
      printf("Imposible borrar %s: %s\n", args[i], strerror(errno));
  }
}

void Cmd_deltree (char *args[]) {
  if (args[0] == NULL) ShowCurrentDir();
  for (int i = 0; args[i] != NULL; i++) RemoveTree(args[i]);
}

void Cmd_listfile (char *args[]) {

  int longFlag = 0, linkFlag = 0, accFlag = 0;
  int i = 0;

  // Read the args and toggle the flags
  for (; args[i] != NULL && args[i][0] == '-'; i++) {
    if (!strcmp(args[i], "-long")) longFlag = 1;
    else if (!strcmp(args[i], "-link")) linkFlag = 1;
    else if (!strcmp(args[i], "-acc")) accFlag = 1;
    else break;
  }

  if (args[i] == NULL) ShowCurrentDir();

  for (; args[i] != NULL; i++)
    PrintEntry(args[i], args[i], longFlag, linkFlag, accFlag);
}

void Cmd_list (char *args[]) {

  int longFlag = 0, linkFlag = 0, accFlag = 0, hidFlag = 0, recMode = 0;
  int i = 0;

  // Read the args and toggle the flags
  for (; args[i] != NULL && args[i][0] == '-'; i++) {
    if (!strcmp(args[i], "-long")) longFlag = 1;
    else if (!strcmp(args[i], "-link")) linkFlag = 1;
    else if (!strcmp(args[i], "-acc")) accFlag = 1;
    else if (!strcmp(args[i], "-hid")) hidFlag = 1;
    else if (!strcmp(args[i], "-recb")) recMode = 1;
    else if (!strcmp(args[i], "-reca")) recMode = 2;
    else break;
  }

  if (args[i] == NULL) ShowCurrentDir();

  for (; args[i] != NULL; i++)
    ListDirectory(args[i], longFlag, linkFlag, accFlag, hidFlag, recMode);
}

// CUSTOM COMMANDS FOR EASIER SHELL NAVIGATION

void Cmd_clear (char *args[]) {
  const char seq[] = "\033[H\033[2J\033[3J";
  write(STDOUT_FILENO, seq, sizeof(seq) - 1);
}

void Cmd_l (char *args[]) {
  char *largs[] = {"-long", ".", NULL};
  Cmd_list(largs);
}

void Cmd_cd (char *args[]) { Cmd_chdir(args); }

// P2 Commands

void Cmd_allocate (char *args[]) {

  if (args[0] == NULL) { PrintBlocks(BLK_ALL); return; }

  if (!strcmp(args[0], "-malloc")) Allocate(args + 1, MALL);
  else if (!strcmp(args[0], "-createshared")) Allocate(args + 1, CSHM);
  else if (!strcmp(args[0], "-shared")) Allocate(args + 1, SHM);
  else if (!strcmp(args[0], "-mmap")) Allocate(args + 1, MMAP);
  else printf("uso: allocate [-malloc|-shared|-createshared|-mmap] ....\n");
}

void Cmd_deallocate (char *args[]) {

  if (args[0] == NULL) { PrintBlocks(BLK_ALL); return; }

  if (!strcmp(args[0], "-malloc")) Deallocate(args + 1, MALL);
  else if (!strcmp(args[0], "-shared")) Deallocate(args + 1, SHM);
  else if (!strcmp(args[0], "-mmap")) Deallocate(args + 1, MMAP);
  else if (!strcmp(args[0], "-delkey")) DeleteSharedKey(args + 1);
  else DeallocateAddr(args[0]);
}

void Cmd_memory (char *args[]) {

  if (args[0] == NULL || !strcmp(args[0], "-all")) {
    PrintMem(MEM_VARS);
    PrintMem(MEM_FUNCS);
    PrintBlocks(BLK_ALL);
    return;
  }

  if (!strcmp(args[0], "-blocks")) PrintBlocks(BLK_ALL);
  else if (!strcmp(args[0], "-funcs")) PrintMem(MEM_FUNCS);
  else if (!strcmp(args[0], "-vars")) PrintMem(MEM_VARS);
  else if (!strcmp(args[0], "-pmap")) PrintMem(MEM_PMAP);
  else printf("Opcion %s no contemplada\n", args[0]);
}

void Cmd_io (char *args[]) {
  if (args[0] != NULL && !strcmp(args[0], "read")) Read(args + 1, IO_NAME);
  else if (args[0] != NULL && !strcmp(args[0], "write"))
    Write(args + 1, IO_NAME);
  else printf("uso: i-o [read|write] ......\n");
}

void Cmd_memfill (char *args[]) { MemFill(args); }

void Cmd_memdump (char *args[]) { MemDump(args); }

void Cmd_read (char *args[]) { Read(args, IO_FD); }

void Cmd_write (char *args[]) { Write(args, IO_FD); }

void Cmd_recurse (char *args[]) {
  if (args[0] == NULL) return;
  Recurse(atoi(args[0]));
}

// P3 Commands

void Cmd_getuid (char *args[]) { Credentials(NULL); }

void Cmd_setuid (char *args[]) { Credentials(args); }

void Cmd_prio (char *args[]) { Priority(args); }

void Cmd_path (char *args[]) {

  int result = 0;

  if (args[0] == NULL) { PrintPath(); return; }

  if (!strcmp(args[0], "-add")) result = AddPathDir(args[1]);
  else if (!strcmp(args[0], "-del")) result = RemovePathDir(args[1]);
  else if (!strcmp(args[0], "-clear")) ClearPath();
  else if (!strcmp(args[0], "-path")) ImportPath(1);

  // Shortcuts found on the reference shell. Not needed
  else if (args[0][0] == '+') result = AddPathDir(args[0] + 1);
  else if (args[0][0] == '-') result = RemovePathDir(args[0] + 1);
  else { printf("Argumento incorrecto %s\n", args[0]); return; }

  if (result == -1)
    printf("Imposible realizar operacion %s: %s\n", args[0], strerror(errno));
}

void Cmd_showenv (char *args[]) {
  if (args[0] == NULL) ShowEnv(ENV_ARG3);
  else if (!strcmp(args[0], "-environ")) ShowEnv(ENV_ENVIRON);
  else if (!strcmp(args[0], "-addr")) ShowEnv(ENV_ADDR);
  else printf("Uso: showenv [-environ|-addr]\n");
}

void Cmd_showvar (char *args[]) {
  if (args[0] == NULL) ShowEnv(ENV_ARG3);
  else ShowVar(args[0]);
}

void Cmd_changevar (char *args[]) {

  if (args[0] == NULL || args[1] == NULL || args[2] == NULL) {
    printf("Uso: changevar [-a|-e|-p] var valor\n");
    return;
  }

  if (!strcmp(args[0], "-a")) ChangeVar(args + 1, ENV_ARG3);
  else if (!strcmp(args[0], "-e")) ChangeVar(args + 1, ENV_ENVIRON);
  else if (!strcmp(args[0], "-p")) ChangeVar(args + 1, ENV_PUTENV);
  else printf("Uso: changevar [-a|-e|-p] var valor\n");
}

void Cmd_fork (char *args[]) { ForkShell(); }

void Cmd_ejec (char *args[]) { Execute(args, EJEC, 0); }

void Cmd_ejecpri (char *args[]) { Execute(args, EJEC, 1); }

void Cmd_pplano (char *args[]) { Execute(args, PPLANO, 0); }

void Cmd_pplanopri (char *args[]) { Execute(args, PPLANO, 1); }

void Cmd_splano (char *args[]) { Execute(args, SPLANO, 0); }

void Cmd_splanopri (char *args[]) { Execute(args, SPLANO, 1); }

void Cmd_jobs (char *args[]) { PrintJobs(); }

void Cmd_deljobs (char *args[]) {
  for (int i = 0; args[i] != NULL; i++) {
    if (!strcmp(args[i], "-term")) DeleteJobs(JOB_FINISHED);
    else if (!strcmp(args[i], "-sig")) DeleteJobs(JOB_SIGNALED);
  }
  PrintJobs();
}
