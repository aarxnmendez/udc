#include <pwd.h>
#include <errno.h>
#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/resource.h>

#include "proctools.h"
#include "simplelist.h"

extern char **environ;

static char ***mainEnv;       // Address of main's third argument
static SimpleList envStrings; // Strings allocated by changevar, freed at exit

/*
 *
 *
 *      -----------------
 *         CREDENTIALS
 *      -----------------
 *
 *
 */

// * Aux function
// Login of the user with that uid, or ??????? if it doesn't exist
static const char *UserName (uid_t uid) {
  struct passwd *pw = getpwuid(uid); // Get the passwd struct from the
                                     // /etc/passwd with the pw_name
  return (pw != NULL) ? pw->pw_name : "???????";
}

// Every process has a real credential (the user that executed it) and an
// effective one (the one used to check permissions). They are only different
// when the executable has the setuid bit.
// Without arguments (or with args NULL) shows both credentials. With a uid, or
// with -l and a login, changes the effective one. A normal user can only set it
// to its real or saved credential (the owner of the file when the executable
// has the setuid bit)
void Credentials (char *args[]) {

  uid_t uid;

  // No valid arguments to change the credential, just show it
  if (args == NULL || args[0] == NULL ||
      (!strcmp(args[0], "-l") && args[1] == NULL)) {
    uid_t real = getuid(), eff = geteuid();
    printf("Credencial real: %d, (%s)\n", (int) real, UserName(real));
    printf("Credencial efectiva: %d, (%s)\n", (int) eff, UserName(eff));
    return;
  }

  // If -l param is given, a name must be provided, so getpwnam finds a line in
  // /etc/passwd that has that pw_name and get its pw_uid. If there's no -l,
  // just parse the first argument given to a uid
  if (!strcmp(args[0], "-l")) {
    struct passwd *pw = getpwnam(args[1]); // Get the passwd struct from the
                                           // /etc/passwd with the pw_uid
    if (pw == NULL) { printf("Usuario no existente %s\n", args[1]); return; }
    uid = pw->pw_uid;

  } else uid = (uid_t) atoi(args[0]);

  if (setuid(uid) == -1) perror("Imposible cambiar credencial");
}

/*
 *
 *
 *      --------------
 *         PRIORITY
 *      --------------
 *
 *
 */

// Without value shows the priority of pid (the shell if there's no pid), with
// value changes it. Lowering the value (more priority) needs privileges
void Priority (char *args[]) {

  // If no args, get current proccess pid, otherwise parse first arg
  pid_t pid = (args[0] == NULL) ? getpid() : (pid_t) atoi(args[0]);
  int prio;

  // Only if the two arguments were given, change the proccess priority
  if (args[0] != NULL && args[1] != NULL) {
    if (setpriority(PRIO_PROCESS, pid, atoi(args[1])) == -1)
      printf("Imposible cambiar prioridad del proceso %d: %s\n",
        (int) pid, strerror(errno)
      );
    return;
  }

  errno = 0;
  prio = getpriority(PRIO_PROCESS, pid);

  if (prio == -1 && errno != 0) // -1 is a valid priority, so errno is the only
                                // way to know if it failed
    printf("Imposible obtener prioridad de proceso %d: %s\n",
      (int) pid, strerror(errno)
    );

  else printf("Prioridad del proceso %d es %d\n", (int) pid, prio);
}

/*
 *
 *
 *      -----------------
 *         ENVIRONMENT
 *      -----------------
 *
 *
 */

void InitEnv (char ***env) { mainEnv = env; }

// * From the help code
int SearchVariable (char *var, char *e[]) {
  size_t len = strlen(var);
  for (int pos = 0; e[pos] != NULL; pos++)
    if (!strncmp(e[pos], var, len) && e[pos][len] == '=') return pos;
  errno = ENOENT;
  return -1;
}

// * Aux function
// Allocates "var=val" and keeps it in envStrings so it can be freed at exit
static char *NewEnvString (char *var, char *val) {

  size_t len = strlen(var) + strlen(val) + 2;
  char *s = malloc(len);
  if (s == NULL) return NULL;
  snprintf(s, len, "%s=%s", var, val);

  if (AddElement(envStrings, s) == -1) {
    int aux = errno;
    free(s);
    errno = aux;
    return NULL;
  }
  return s;
}

// * From the help code
// Replaces an existing variable in e directly (does not create new ones)
static int ChangeVariable (char *var, char *val, char *e[]) {

  int pos;
  char *s;

  if ((pos = SearchVariable(var, e)) == -1) return -1;
  if ((s = NewEnvString(var, val)) == NULL) return -1;
  e[pos] = s;
  return pos;
}

// * Aux function
// Print function for showing env variables, its addresses, content and pointers
static void PrintEnvArray (char *e[], const char *name) {
  for (int i = 0; e[i] != NULL; i++)
    printf("%p->%s[%d]=(%p) %s\n",
      (void *) &e[i], name, i, (void *) e[i], e[i]
    );
}

void ShowEnv (EnvAccess access) {
  switch (access) {
  case ENV_ARG3:
    PrintEnvArray(*mainEnv, "main arg3");
    break;
  case ENV_ENVIRON:
    PrintEnvArray(environ, "environ");
    break;
  case ENV_ADDR:
    printf("environ:   %p (almacenado en %p)\n",
      (void *) environ, (void *) &environ
    );
    printf("main arg3: %p (almacenado en %p)\n",
      (void *) *mainEnv, (void *) mainEnv
    );
    break;
  default:
    break;
  }
}

void ShowVar (char *name) {

  char **e = *mainEnv;
  char *val;
  int pos;

  if ((pos = SearchVariable(name, e)) != -1)
    printf("Con arg3 main %s(%p) @%p\n",
      e[pos], (void *) e[pos], (void *) &e[pos]
    );

  if ((pos = SearchVariable(name, environ)) != -1)
    printf("  Con environ %s(%p) @%p\n",
      environ[pos], (void *) environ[pos], (void *) &environ[pos]
    );

  if ((val = getenv(name)) != NULL)
    printf("   Con getenv %s(%p)\n", val, (void *) val);
}

void ChangeVar (char *args[], EnvAccess access) {

  char *var = args[0], *val = args[1], *s;
  int result = -1;

  switch (access) {
  case ENV_ARG3:
    result = ChangeVariable(var, val, *mainEnv);
    break;
  case ENV_ENVIRON:
    result = ChangeVariable(var, val, environ);
    break;
  case ENV_PUTENV:
    if ((s = NewEnvString(var, val)) != NULL) result = putenv(s);
    break;
  default:
    break;
  }

  if (result == -1) perror("Imposible cambiar variable");
}

void FreeEnvStrings (void) { ClearList(envStrings); }

/*
 *
 *
 *      -------------
 *         SIGNALS
 *      -------------
 *
 *
 */

// * From the help code
static const struct {
  const char *name;
  int sig;
} sigTable[] = {
  {"HUP", SIGHUP},
  {"INT", SIGINT},
  {"QUIT", SIGQUIT},
  {"ILL", SIGILL},
  {"TRAP", SIGTRAP},
  {"ABRT", SIGABRT},
  {"IOT", SIGIOT},
  {"BUS", SIGBUS},
  {"FPE", SIGFPE},
  {"KILL", SIGKILL},
  {"USR1", SIGUSR1},
  {"SEGV", SIGSEGV},
  {"USR2", SIGUSR2},
  {"PIPE", SIGPIPE},
  {"ALRM", SIGALRM},
  {"TERM", SIGTERM},
  {"CHLD", SIGCHLD},
  {"CONT", SIGCONT},
  {"STOP", SIGSTOP},
  {"TSTP", SIGTSTP},
  {"TTIN", SIGTTIN},
  {"TTOU", SIGTTOU},
  {"URG", SIGURG},
  {"XCPU", SIGXCPU},
  {"XFSZ", SIGXFSZ},
  {"VTALRM", SIGVTALRM},
  {"PROF", SIGPROF},
  {"WINCH", SIGWINCH},
  {"IO", SIGIO},
  {"SYS", SIGSYS},
// Signals that don't exist on every system
#ifdef SIGPOLL
  {"POLL", SIGPOLL},
#endif
#ifdef SIGPWR
  {"PWR", SIGPWR},
#endif
#ifdef SIGEMT
  {"EMT", SIGEMT},
#endif
#ifdef SIGINFO
  {"INFO", SIGINFO},
#endif
#ifdef SIGSTKFLT
  {"STKFLT", SIGSTKFLT},
#endif
#ifdef SIGCLD
  {"CLD", SIGCLD},
#endif
#ifdef SIGLOST
  {"LOST", SIGLOST},
#endif
#ifdef SIGCANCEL
  {"CANCEL", SIGCANCEL},
#endif
#ifdef SIGTHAW
  {"THAW", SIGTHAW},
#endif
#ifdef SIGFREEZE
  {"FREEZE", SIGFREEZE},
#endif
#ifdef SIGLWP
  {"LWP", SIGLWP},
#endif
#ifdef SIGWAITING
  {"WAITING", SIGWAITING},
#endif
  {NULL, -1},
};

// * From the help code
const char *SignalName (int sig) {
  for (int i = 0; sigTable[i].name != NULL; i++)
    if (sig == sigTable[i].sig) return sigTable[i].name;
  return "SIGUNKNOWN";
}
