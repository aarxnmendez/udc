#ifndef COMMANDS_H
#define COMMANDS_H

#include <grp.h>
#include <pwd.h>
#include <fcntl.h>
#include <dirent.h>
#include <limits.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <sys/utsname.h>

#define MAXNAME 1024

struct COMMAND {
  char *name;
  void (*func)(char **);
  const char *help;
};

extern struct COMMAND C[];

// P1
void Cmd_end (char *args[]);
void Cmd_date (char *args[]);
void Cmd_pid (char *args[]);
void Cmd_authors (char *args[]);
void Cmd_sysinfo (char *args[]);
void Cmd_help (char *args[]);
void Cmd_chdir (char *args[]);
void Cmd_open (char *args[]);
void Cmd_close (char *args[]);
void Cmd_listopen (char *args[]);
void Cmd_dup (char *args[]);
void Cmd_lseek (char *args[]);
void Cmd_readstr (char *args[]);
void Cmd_writestr (char *args[]);
void Cmd_makefile (char *args[]);
void Cmd_makedir (char *args[]);
void Cmd_delete (char *args[]);
void Cmd_deltree (char *args[]);
void Cmd_listfile (char *args[]);
void Cmd_list (char *args[]);

// Custom commands for easier shell navigation
void Cmd_clear (char *args[]);
void Cmd_l (char *args[]);
void Cmd_cd (char *args[]);

// P2
void Cmd_allocate (char *args[]);
void Cmd_deallocate (char *args[]);
void Cmd_memory (char *args[]);
void Cmd_io (char *args[]);
void Cmd_read (char *args[]);
void Cmd_write (char *args[]);
void Cmd_memfill (char *args[]);
void Cmd_memdump (char *args[]);
void Cmd_recurse (char *args[]);

#endif // COMMANDS_H
