#include <pwd.h>
#include <time.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/resource.h>

#include "path.h"
#include "process.h"
#include "commands.h"
#include "proctools.h"
#include "simplelist.h"

#define MAXENV 1024 // Variables on the environment of a progspec

extern char **environ;

static SimpleList jobList;

// * Aux function
// Gives a str to each JobState
static const char *StateName (JobState s) {
  switch (s) {
  case JOB_ACTIVE:
    return "ACTIVO";
  case JOB_FINISHED:
    return "TERMINADO";
  case JOB_SIGNALED:
    return "SENALADO";
  case JOB_STOPPED:
    return "PARADO";
  }
  return "?";
}

// * Aux function
// Joins the arguments of tr with spaces into buf, to save the command line
static void JoinArgs (char *tr[], char *buf, size_t size) {
  buf[0] = '\0';
  for (int i = 0; tr[i] != NULL; i++) {
    if (i > 0) strncat(buf, " ", size - strlen(buf) - 1);
    strncat(buf, tr[i], size - strlen(buf) - 1);
  }
}

// * Aux function for Launch
// Adds a process that was just launched in the background to the jobList
static int AddJob (pid_t pid, char *tr[]) {

  Job *j = malloc(sizeof(Job));
  if (j == NULL) {
    perror("Imposible asignar memoria");
    return -1;
  }

  j->pid = pid;
  j->uid = geteuid();
  j->launch_time = time(NULL);
  j->state = JOB_ACTIVE; // Every process is inserted as active
  j->value = 0;
  JoinArgs(tr, j->cmdline, sizeof(j->cmdline));

  int pos = AddElement(jobList, j);
  if (pos == -1) {
    int aux = errno;
    free(j);
    errno = aux;
  }
  return pos;
}

/*
 *
 *     ---------------
 *        EXECUTION
 *     ---------------
 *
 */

// Replaces the current process with the progspec [VAR1 ...] prog [args...]
static int ExecProgspec (char *tr[], int *prio) {

  char *env[MAXENV];
  char *path;
  int n = 0, pos;

  // Leading tokens that match existing env vars form the custom environment
  while (tr[n] != NULL && n < MAXENV - 1 &&
         (pos = SearchVariable(tr[n], environ)) != -1)
    env[n++] = environ[pos];
  env[n] = NULL;

  if ((path = FindExecutable(tr[n])) == NULL) { errno = EFAULT; return -1; }

  if (prio != NULL && setpriority(PRIO_PROCESS, getpid(), *prio) == -1) {
    int aux = errno;
    printf("Imposible cambiar prioridad: %s\n", strerror(aux));
    errno = aux;
    return -1;
  }

  fflush(stdout);
  return execve(path, tr + n, (n == 0) ? environ : env);
}

static void Launch (char *tr[], int *prio, int background) {

  pid_t pid;

  fflush(stdout);
  if ((pid = fork()) == -1) { perror("Imposible crear proceso"); return; }

  if (pid == 0) {
    ExecProgspec(tr, prio);
    printf("No ejecutado: %s\n", strerror(errno));
    FreeShell();
    exit(255);
  }

  if (background) AddJob(pid, tr);
  else waitpid(pid, NULL, 0);
}

void Execute (char *tr[], ExecMode mode, int withPrio) {

  int prio, *pprio = NULL;

  if (withPrio) {
    if (tr[0] == NULL) return;
    prio = atoi(tr[0]);
    pprio = &prio;
    tr++;
  }

  switch (mode) {
  case EJEC:
    ExecProgspec(tr, pprio);
    printf("Imposible ejecutar: %s\n", strerror(errno));
    break;
  case PPLANO:
    Launch(tr, pprio, 0);
    break;
  case SPLANO:
    Launch(tr, pprio, 1);
    break;
  }
}

// * From the help code
// Child keeps running as a shell with an empty jobs list; parent waits for it
void ForkShell (void) {

  pid_t pid;

  fflush(stdout);
  if ((pid = fork()) == -1) { perror("Imposible crear proceso"); return; }

  if (pid == 0) {
    FreeJobsList(); // Free the father jobs to prevent having the new shell as a
                    // child process
    printf("ejecutando proceso %d\n", (int) getpid());
    return;
  }

  waitpid(pid, NULL, 0);
}

/*
 *
 *     ----------
 *        JOBS
 *     ----------
 *
 */

// Non-blocking state update using waitpid
static void UpdateJob (Job *j) {

  int status;

  if (j->state != JOB_ACTIVE && j->state != JOB_STOPPED) return;

  if (waitpid(j->pid, &status, WNOHANG | WUNTRACED | WCONTINUED) != j->pid)
    return;

  if (WIFEXITED(status)) {
    j->state = JOB_FINISHED;
    j->value = WEXITSTATUS(status);
  } else if (WIFSIGNALED(status)) {
    j->state = JOB_SIGNALED;
    j->value = WTERMSIG(status);
  } else if (WIFSTOPPED(status)) {
    j->state = JOB_STOPPED;
    j->value = WSTOPSIG(status);
  } else if (WIFCONTINUED(status)) {
    j->state = JOB_ACTIVE;
    j->value = 0;
  }
}

static void PrintJob (Job *j) {

  char datebuf[32];
  struct passwd *pw = getpwuid(j->uid);

  strftime(datebuf,
    sizeof(datebuf), "%Y/%m/%d %H:%M:%S", localtime(&j->launch_time)
  );

  printf("%6d %s p=%d %s %s ",
    (int) j->pid, (pw != NULL) ? pw->pw_name : "???????",
    getpriority(PRIO_PROCESS, j->pid), datebuf, StateName(j->state)
  );

  if (j->state == JOB_SIGNALED || j->state == JOB_STOPPED)
    printf("(%s) %s\n", SignalName(j->value), j->cmdline);
  else printf("(%03d) %s\n", j->value, j->cmdline);
}

void PrintJobs (void) {
  int len = ListLength(jobList);
  for (int i = 0; i < len; i++) {
    Job *j = GetElementAtPos(jobList, i);
    UpdateJob(j);
    PrintJob(j);
  }
}

void DeleteJobs (JobState s) {

  // Backwards to avoid skipping entries after removal
  for (int i = ListLength(jobList) - 1; i >= 0; i--) {
    Job *j = GetElementAtPos(jobList, i);
    UpdateJob(j);
    if (j->state == s) RemoveElementAtPos(jobList, i);
  }
}

void FreeJobsList (void) { ClearList(jobList); }
