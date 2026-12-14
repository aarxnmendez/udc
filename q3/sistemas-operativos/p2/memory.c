#include <time.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/shm.h>
#include <sys/mman.h>
#include <sys/stat.h>

#include "files.h"
#include "memory.h"
#include "memtools.h"
#include "simplelist.h"

// Signature of the match functions needed on FindBlock
typedef int (*BlockMatch)(const Block *b, const void *arg);

static SimpleList blockList;

// * Aux function
// Gives a str to each BlockType
static const char *TypeName (BlockType t) {
  switch (t) {
  case BLK_MALLOC:
    return "malloc";
  case BLK_SHARED:
    return "shared";
  case BLK_MMAP:
    return "mmap";
  }
  return "?";
}

// * Aux function
// Comparing function requested by simplelist to its custom
// functions like RemoveElement or FindElement
static int CmpBlockAddr (void *a, void *b) {
  void *pa = ((Block *) a)->address;
  void *pb = ((Block *) b)->address;
  return (pa > pb) - (pa < pb);
}

// * Aux function for allocation methods
// Adds a previously checked allocated block to the blocklist
static int AddBlock (
  void *address, size_t size, BlockType type, key_t key, const char *filename,
  int fd
) {

  Block *b = malloc(sizeof(Block));
  if (b == NULL) {
    perror("Imposible asignar memoria");
    return -1;
  }

  b->address = address;
  b->size = size;
  b->alloc_time = time(NULL);
  b->type = type;
  b->key = key;
  b->fd = fd;
  memset(b->filename, 0, sizeof(b->filename));
  if (filename != NULL) strncpy(b->filename, filename, sizeof(b->filename) - 1);

  int pos = AddElement(blockList, b);
  if (pos == -1) {
    int aux = errno;
    free(b);
    errno = aux;
  }
  return pos;
}

/*
 *      PRINTING FUNCTIONS
 */

// Printing function needed for the simplelist
static void PrintBlock (void *el) {
  Block *b = (Block *) el;
  char datebuf[32];
  strftime(datebuf, sizeof(datebuf), "%b %e %H:%M", localtime(&b->alloc_time));
  printf("%20p %16lu %s ", b->address, (unsigned long) b->size, datebuf);
  if (b->type == BLK_SHARED)
    printf("shared (key %lu)\n", (unsigned long) b->key);
  else if (b->type == BLK_MMAP)
    printf("%s  (descriptor %d)\n", b->filename, b->fd);
  else printf("%s\n", TypeName(b->type));
}

// Prints the blocks of type t, or every block with BLK_ALL
void PrintBlocks (BlockType t) {
  if (t == BLK_ALL)
    printf("******Lista de bloques asignados para el proceso %d\n", getpid());
  else
    printf("******Lista de bloques asignados %s para el proceso %d\n",
      TypeName(t), getpid()
    );
  int len = ListLength(blockList);
  for (int i = 0; i < len; i++) {
    Block *b = GetElementAtPos(blockList, i);
    if (b != NULL && (t == BLK_ALL || b->type == t)) PrintBlock(b);
  }
}

/*
 *      MATCHING FUNCTIONS
 *
 *      These functions are given to FindBlock to find a block if it matches
 *      the size, key, fd or filename with a given one
 */

static int MatchSize (const Block *b, const void *arg) {
  return b->size == *(const size_t *) arg;
}

static int MatchKey (const Block *b, const void *arg) {
  return b->key == *(const key_t *) arg;
}

static int MatchFd (const Block *b, const void *arg) {
  return b->fd == *(const int *) arg;
}

static int MatchFilename (const Block *b, const void *arg) {
  return !strcmp(b->filename, (const char *) arg);
}

// Returns the first block of type t that matches, or NULL if there isn't any
static Block *FindBlock (BlockType t, BlockMatch match, const void *arg) {
  int len = ListLength(blockList);
  for (int i = 0; i < len; i++) {
    Block *b = GetElementAtPos(blockList, i);
    if (b != NULL && b->type == t && match(b, arg)) return b;
  }
  return NULL;
}

// * Aux function for commands.c
// To prevent the user from closing the fd of a mapped file with close fd, the
// -f flag is needed on close. This function checks if the fd belongs to a
// mapping before closing it. In that case the force flag is needed to close it,
// and if force is on, the fd of the corresponding block turns to -1, so the
// mapping is kept in memory
int ReleaseMappedFd (int fd, int force) {
  Block *b = FindBlock(BLK_MMAP, MatchFd, &fd);
  if (b == NULL) return 0;
  if (!force) return -1;
  b->fd = -1;
  return 0;
}

/*
 *
 *     ----------------
 *        ALLOCATION
 *     ----------------
 *
 */

// * From the help code
// Function where the real shared memory allocation happens
// via system calls like shmget, shmat, shmctl,...
static void *GetSHMemory (key_t key, size_t size) {

  void *p;
  int aux, id, flags = 0777;
  struct shmid_ds s;

  // Set flags
  if (size) flags = flags | IPC_CREAT | IPC_EXCL;
  if (key == IPC_PRIVATE) { errno = EINVAL; return NULL; }

  // Get shmid
  if ((id = shmget(key, size, flags)) == -1) return (NULL);

  // Attach the segment to the process page table via shmat
  if ((p = shmat(id, NULL, 0)) == (void *) -1) {
    aux = errno;
    if (size) shmctl(id, IPC_RMID, NULL);
    errno = aux;
    return (NULL);
  }

  // Get info of the new segment and add it to the block list
  if (shmctl(id, IPC_STAT, &s) == -1 ||
      AddBlock(p, s.shm_segsz, BLK_SHARED, key, NULL, -1) == -1) {
    aux = errno;
    shmdt(p);
    if (size) shmctl(id, IPC_RMID, NULL);
    errno = aux;
    return (NULL);
  }
  return p;
}

// * From the help code
// Function where the real mmap allocation happens, it opens the file,
// gets its fd and maps it to the virtual memory of the process
static void *MapFile (char *file, int prot) {

  int fd, aux, map = MAP_PRIVATE, mode = O_RDONLY;
  struct stat s;
  void *p;
  char name[256 + 16];

  if (prot & PROT_WRITE) mode = O_RDWR;

  // Gets the fd of the file
  if (stat(file, &s) == -1 || (fd = open(file, mode)) == -1) return NULL;

  // Map the file to the memory
  if ((p = mmap(NULL, s.st_size, prot, map, fd, 0)) == MAP_FAILED) {
    aux = errno;
    close(fd);
    errno = aux;
    return NULL;
  }

  // Registers the mapped memory block in the block list
  if (AddBlock(p, s.st_size, BLK_MMAP, (key_t) 0, file, fd) == -1) {
    aux = errno;
    munmap(p, s.st_size);
    close(fd);
    errno = aux;
    return NULL;
  }

  // The fd stays open while mapped, it is added to the file list then
  snprintf(name, sizeof(name), "Mapeo de %s", file);
  AddNewFile(fd, name, mode);
  return p;
}

// Malloc allocation
static void AllocMalloc (char *tr[]) {

  size_t size;
  void *p;

  size = (size_t) strtoull(tr[0], NULL, 10);
  if (size == 0) { printf("No se asignan bloques de 0 bytes\n"); return; }

  if ((p = malloc(size)) == NULL) {
    printf("Imposible obtener memoria con malloc: %s\n", strerror(errno));
    return;
  }

  if (AddBlock(p, size, BLK_MALLOC, (key_t) 0, NULL, -1) == -1) {
    printf("Imposible insertar en lista: %s\n", strerror(errno));
    free(p);
    return;
  }

  printf("Asignados %llu bytes en %p\n", (unsigned long long) size, p);
}

// Shared memory allocation, wrapper for GetSHMemory where
// the memory is really managed via shmget, shmat,...
static void AllocShared (char *tr[], int create) {

  key_t key;
  size_t size = 0;
  void *p;

  // Get the key from the first argument of the call
  key = (key_t) strtoul(tr[0], NULL, 10);

  // If create flag is active, get the size from the second argument of the
  // call, size different from 0 will trigger the creation of the new shared
  // memory segment in the GetSHMemory function
  if (create) {
    size = (size_t) strtoul(tr[1], NULL, 10);
    if (size == 0) { printf("No se asignan bloques de 0 bytes\n"); return; }
  }

  if ((p = GetSHMemory(key, size)) == NULL)
    printf("Imposible asignar memoria compartida clave %lu: %s\n",
      (unsigned long) key, strerror(errno)
    );
  else if (create)
    printf("Asignados %lu bytes en %p\n", (unsigned long) size, p);
  else
    printf("Memoria compartida de clave %lu  en %p\n", (unsigned long) key, p);
}

// Mmap memory allocation, wrapper for the MapFile function
// where the memory is really managed
static void AllocMmap (char *tr[]) {

  char *perm;
  void *p;
  int prot = 0;

  if ((perm = tr[1]) != NULL && strlen(perm) < 4) {
    if (strchr(perm, 'r') != NULL) prot |= PROT_READ;
    if (strchr(perm, 'w') != NULL) prot |= PROT_WRITE;
    if (strchr(perm, 'x') != NULL) prot |= PROT_EXEC;
    // If no r, w or x were introduced, prot is PROT_NONE
  }

  if ((p = MapFile(tr[0], prot)) == NULL) perror("Imposible mapear fichero");
  else printf("fichero %s mapeado en %p\n", tr[0], p);
}

// Public function for any allocation method
void Allocate (char *tr[], Mode mode) {
  switch (mode) {

  case MALL:
    if (tr[0] == NULL) PrintBlocks(BLK_MALLOC);
    else AllocMalloc(tr);
    break;

  case CSHM:
    if (tr[0] == NULL || tr[1] == NULL) PrintBlocks(BLK_SHARED);
    else AllocShared(tr, 1);
    break;

  case SHM:
    if (tr[0] == NULL) PrintBlocks(BLK_SHARED);
    else AllocShared(tr, 0);
    break;

  case MMAP:
    if (tr[0] == NULL) PrintBlocks(BLK_MMAP);
    else AllocMmap(tr);
    break;
  }
}

/*
 *
 *     ------------------
 *        DEALLOCATION
 *     ------------------
 *
 */

// Frees the memory of a block using the appropriate function according to its
// type, the block itself remains on the list, it is removed on the
// DeallocateBlock function
static int ReleaseBlock (Block *b) {

  switch (b->type) {
  case BLK_MALLOC:
    free(b->address);
    return 0;
  case BLK_SHARED:
    return shmdt(b->address);
  case BLK_MMAP:
    if (munmap(b->address, b->size) == -1) return -1;
    // In this case, closing the fd is also needed, only if
    // the fd was not closed before with close -force
    if (b->fd != -1) { close(b->fd); RemoveFile(b->fd); }
    return 0;
  }
  return -1;
}

// Removes a block from the list after freeing the memory of that block using
// the ReleaseBlock function
static void DeallocateBlock (Block *b) {

  void *p = b->address; // Keep the address to remove the block from the block
                        // list after ReleaseBlock if successful (optional in
                        // this case, just good practice)

  if (ReleaseBlock(b) == -1) {
    if (b->type == BLK_SHARED)
      printf("Imposible desmapear memoria compartida en %p: %s\n",
        p, strerror(errno)
      );
    else
      printf("Imposible desmapear %s en %p: %s\n",
        b->filename, p, strerror(errno)
      );
    return;
  }

  // Remove the block from the list
  Block key = {.address = p};
  if (RemoveElement(blockList, &key, CmpBlockAddr) == -1)
    printf("Imposible quitar de lista: %s\n", strerror(errno));
}

// Given an address, find that block in the blocks list and
// deallocate it via the DeallocateBlock function
void DeallocateAddr (char *addr) {

  void *p = StrToPointer(addr);
  if (p == NULL) { PrintBlocks(BLK_ALL); return; }

  // Search the block in the blockList by its address
  Block key = {.address = p};
  int pos = FindElement(blockList, &key, CmpBlockAddr);

  if (pos == -1) {
    printf("Direccion %p no asignada con malloc, shared o mmap\n", p);
    return;
  }

  // Obtain the block and deallocate it
  Block *b = GetElementAtPos(blockList, pos);
  DeallocateBlock(b);
}

// Given a key of a shared memory segment, flags it for elimination
void DeleteSharedKey (char *args[]) {

  key_t key;
  int id;
  char *givenKey = args[0];

  // Gets the givenKey on a key_t variable
  if (givenKey == NULL ||
      (key = (key_t) strtoul(givenKey, NULL, 10)) == IPC_PRIVATE) {
    printf("      delkey necesita clave_valida\n");
    return;
  }

  // Get the shmid with the key_t key
  if ((id = shmget(key, 0, 0666)) == -1) {
    perror("shmget: imposible obtener memoria compartida");
    return;
  }

  // Gives the instruction to the kernel to eliminate the shared memory segment
  // that corresponds to that shmid. This will flag the shm segment so any other
  // process can not attach to it and when every process detaches from it, the
  // segment will be eliminated
  if (shmctl(id, IPC_RMID, NULL) == -1)
    perror("shmctl: imposible eliminar memoria compartida");
}

// * Aux function
// Releases every block on the list to end the shell
void FreeBlocksList (void) {

  for (int i = ListLength(blockList) - 1; i >= 0; i--) {
    Block *b = GetElementAtPos(blockList, i);
    if (b != NULL) ReleaseBlock(b);
  }
  ClearList(blockList);
}

/*
 *
 *  DEALLOCATION WRAPPERS
 *
 */

// Malloc memory deallocation, wrapper for the DeallocateBlock function
static void DeallocMalloc (char *tr[]) {

  size_t size;
  Block *b;

  size = (size_t) strtoull(tr[0], NULL, 10);
  if (size == 0) { printf("No se asignan bloques de 0 bytes\n"); return; }

  if ((b = FindBlock(BLK_MALLOC, MatchSize, &size)) == NULL)
    printf("No hay bloque de ese tamano asignado con malloc\n");
  else DeallocateBlock(b);
}

// Shared memory deallocation, wrapper for the DeallocateBlock function
static void DeallocShared (char *tr[]) {

  key_t key;
  Block *b;

  key = (key_t) strtoul(tr[0], NULL, 10);

  if ((b = FindBlock(BLK_SHARED, MatchKey, &key)) == NULL)
    printf("No hay bloque de esa clave mapeado en el proceso\n");
  else DeallocateBlock(b);
}

// Mmap memory deallocation, wrapper for the DeallocateBlock function
static void DeallocMmap (char *tr[]) {

  Block *b;

  if ((b = FindBlock(BLK_MMAP, MatchFilename, tr[0])) == NULL)
    printf("Fichero %s no mapeado\n", tr[0]);
  else DeallocateBlock(b);
}

// Public function for any deallocation method
void Deallocate (char *tr[], Mode mode) {
  switch (mode) {

  case MALL:
    if (tr[0] == NULL) PrintBlocks(BLK_MALLOC);
    else DeallocMalloc(tr);
    break;

  case SHM:
    if (tr[0] == NULL) PrintBlocks(BLK_SHARED);
    else DeallocShared(tr);
    break;

  case MMAP:
    if (tr[0] == NULL) PrintBlocks(BLK_MMAP);
    else DeallocMmap(tr);
    break;

  case CSHM:
    break;
  }
}
