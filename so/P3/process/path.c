#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "path.h"
#include "simplelist.h"

#define MAXPATH 1024

// Every element is a directory (malloc'd string)
static SimpleList pathList;

// * Aux function
// Comparing function requested by simplelist to find a directory
static int CmpDir (void *a, void *b) { return strcmp((char *) a, (char *) b); }

int AddPathDir (const char *dir) {

  char *d;

  // Check if dir was given and copy the dir str to d, required for path list
  // Also checks for duplicates in the current path
  if (dir == NULL) { errno = EFAULT; return -1; }
  if (FindElement(pathList, (void *) dir, CmpDir) != -1) return 0;
  if ((d = strdup(dir)) == NULL) return -1;

  // Tries to introduce the element to the path list, if it fails keeps the
  // errno for the Cmd_path command, and frees d. If insertion goes fine, d will
  // be freed when it is eliminated from the path
  if (AddElement(pathList, d) == -1) {
    int aux = errno;
    free(d);
    errno = aux;
    return -1;
  }
  return 0;
}

// A directory that is not on the path is not an error, nothing is removed
int RemovePathDir (const char *dir) {
  if (dir == NULL) { errno = ENOENT; return -1; }
  RemoveElement(pathList, (void *) dir, CmpDir);
  return 0;
}

void ClearPath (void) { ClearList(pathList); }

void PrintPath (void) {
  int len = ListLength(pathList);
  for (int i = 0; i < len; i++) printf("%s\n", (char *) pathList[i]);
}

void ImportPath (int verbose) {

  char *path, *copy, *dir;
  int n = 0;

  // Get the path from the os env variables
  if ((path = getenv("PATH")) == NULL) {
    printf("Imposible obtener PATH: variable no definida\n");
    return;
  }

  // strtok modifies the string, so it works on a copy of the variable
  if ((copy = strdup(path)) == NULL) {
    perror("Imposible importar PATH");
    return;
  }

  // Parse the path env var content from : to \0 to do a for loop through it and
  // add each of its dirs to the shell own path list
  for (dir = strtok(copy, ":"); dir != NULL; dir = strtok(NULL, ":"))
    if (AddPathDir(dir) != -1) n++;

  free(copy);
  if (verbose) printf("Importados %d directorios en la ruta de busqueda\n", n);
}

// * From the help code
char *FindExecutable (char *name) {

  static char full[MAXPATH];
  int len = ListLength(pathList);

  if (name == NULL || strchr(name, '/') != NULL) return name;

  for (int i = 0; i < len; i++) {
    snprintf(full, sizeof(full), "%s/%s", (char *) pathList[i], name);
    if (access(full, F_OK) == 0) return full;
  }
  return name;
}
