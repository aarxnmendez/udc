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

// Releases everything the shell allocated (lists, blocks, open files...)
void FreeShell (void);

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

// P3
void Cmd_getuid (char *args[]);
void Cmd_setuid (char *args[]);
void Cmd_prio (char *args[]);
void Cmd_path (char *args[]);
void Cmd_showenv (char *args[]);
void Cmd_showvar (char *args[]);
void Cmd_changevar (char *args[]);
void Cmd_fork (char *args[]);
void Cmd_ejec (char *args[]);
void Cmd_ejecpri (char *args[]);
void Cmd_pplano (char *args[]);
void Cmd_pplanopri (char *args[]);
void Cmd_splano (char *args[]);
void Cmd_splanopri (char *args[]);
void Cmd_jobs (char *args[]);
void Cmd_deljobs (char *args[]);

#endif // COMMANDS_H
