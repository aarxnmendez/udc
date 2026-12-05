#ifndef PROCESS_H
#define PROCESS_H

#include <time.h>
#include <sys/types.h>

#define MAXCMDLINE 2048

typedef enum { JOB_ACTIVE, JOB_FINISHED, JOB_SIGNALED, JOB_STOPPED } JobState;
typedef enum { EJEC, PPLANO, SPLANO } ExecMode;

// Background process entry (priority is queried on print)
typedef struct {
  pid_t pid;
  uid_t uid;
  time_t launch_time;
  JobState state;
  int value; // Exit status or signal number
  char cmdline[MAXCMDLINE];
} Job;

void Execute (char *tr[], ExecMode mode, int withPrio);
void ForkShell (void);
void PrintJobs (void);
void DeleteJobs (JobState s);
void FreeJobsList (void);

#endif // PROCESS_H
