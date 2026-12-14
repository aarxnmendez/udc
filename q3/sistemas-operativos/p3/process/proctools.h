#ifndef PROCTOOLS_H
#define PROCTOOLS_H

// Access modes for showenv and changevar
typedef enum { ENV_ARG3, ENV_ENVIRON, ENV_ADDR, ENV_PUTENV } EnvAccess;

void Credentials (char *args[]);
void Priority (char *args[]);

void InitEnv (char ***env);
void ShowEnv (EnvAccess access);
void ShowVar (char *name);
void ChangeVar (char *args[], EnvAccess access);

int SearchVariable (char *var, char *e[]);
const char *SignalName (int sig);
void FreeEnvStrings (void);

#endif // PROCTOOLS_H
