#ifndef LIST_H
#define LIST_H

void PrintEntry (
  const char *path, const char *name, int longFlag, int linkFlag, int accFlag
);
void ListDirectory (
  const char *path, int longFlag, int linkFlag, int accFlag, int hidFlag,
  int recMode
);

#endif // LIST_H
