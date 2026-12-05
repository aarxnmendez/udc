#include <stdio.h>
#include <string.h>

#include "path.h"
#include "files.h"
#include "memory.h"
#include "process.h"
#include "commands.h"
#include "proctools.h"

#define MAXINPUT 2048

void DecideCommand (char *tr[]) {
  int i;
  if (tr[0] == NULL) return;
  for (i = 0; C[i].name != NULL; i++) {
    if (!strcmp(C[i].name, tr[0])) { (*C[i].func)(tr + 1); return; }
  }
  // Not a built-in command, run as foreground program
  Execute(tr, PPLANO, 0);
}

int ParseInput (char *arr, char *pieces[]) {
  int i = 1;
  if ((pieces[0] = strtok(arr, " \n\t")) == NULL) return 0;
  while ((pieces[i] = strtok(NULL, " \n\t")) != NULL) i++;
  return i;
}

void ProcessInput (char *input) {
  char *tr[MAXINPUT / 2 + 1];
  if (ParseInput(input, tr) == 0) return;
  DecideCommand(tr);
}



int main (int argc, char *argv[], char *envp[]) {

  char input[MAXINPUT];
  InitStdFiles();
  InitEnv(&envp); // Save main's third argument

  if (argc > 1 && !strcmp(argv[1], "-p")) ImportPath(0);

  while (1) {
    printf("\n--> ");
    if (fgets(input, MAXINPUT, stdin) == NULL) break;
    ProcessInput(input);
  }

  FreeShell();
  return 0;
}
