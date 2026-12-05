#ifndef PATH_H
#define PATH_H

int AddPathDir (const char *dir);
int RemovePathDir (const char *dir);
void ClearPath (void);
void PrintPath (void);
void ImportPath (int verbose);

// Resolves name using the shell search path (returns name as-is if not found)
char *FindExecutable (char *name);

#endif // PATH_H
