#ifndef MEMTOOLS_H
#define MEMTOOLS_H

// Enum used on the PrintMem function
typedef enum { MEM_VARS, MEM_FUNCS, MEM_PMAP } MemInfo;
// Enum used on the I-O, Read and Write functions
typedef enum { IO_FD, IO_NAME } IOSource;

// Memory tools that don't depend on the blocks list: address parsing, file and
// descriptor I/O, memfill, memdump, memory -vars/-funcs/-pmap and recurse

// Text that isn't an address gives NULL
void *StrToPointer (char *s);

// Read and write between memory and a file name (i-o) or an open descriptor
void Read (char *args[], IOSource src);
void Write (char *args[], IOSource src);

void MemFill (char *tr[]);
void MemDump (char *tr[]);

void PrintMem (MemInfo info);

// Function to demonstrate how the stack moves down through the virtual memory
// addresses with an automatic array, while the static array stays at the same
// address on every call
void Recurse (int n);

#endif // MEMTOOLS_H
