#ifndef MEMORY_H
#define MEMORY_H

#include <time.h>
#include <sys/types.h>

// This define is like part of the BlockType enum,
// used on PrintBlocks to print every type of blocks
#define BLK_ALL ((BlockType) - 1)

typedef enum { BLK_MALLOC, BLK_SHARED, BLK_MMAP } BlockType;
typedef enum { MALL, CSHM, SHM, MMAP } Mode; // Alloc or dealloc methods

// Memory blocks struct, each block is memory reserved with the
// allocate command, it is saved on a simplelist.h
typedef struct {
  void *address;
  size_t size;
  time_t alloc_time;
  BlockType type;
  key_t key;          // BLK_SHARED only
  char filename[256]; // BLK_MMAP   only
  int fd;             // BLK_MMAP   only
} Block;

// Allocation / Deallocation functions
void Allocate (char *tr[], Mode mode);
void Deallocate (char *tr[], Mode mode);

// Deallocation specific function via its address
void DeallocateAddr (char *addr);

// Shared memory deletion via its key
void DeleteSharedKey (char *args[]);

// Prints the blocks of type t, or every block with BLK_ALL
void PrintBlocks (BlockType t);

/*
 *      AUX FUNCTIONS
 */

// Releases every block on the list to end the shell
void FreeBlocksList (void);

// close hook for the descriptors of the mapped files: -1 if fd belongs to a
// mapping and there is no force, otherwise the mapping stays without fd
int ReleaseMappedFd (int fd, int force);

#endif // MEMORY_H
