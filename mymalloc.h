#ifndef MYMALLOC_H
#define MYMALLOC_H

/* Preprocessor macros redirect standard allocator calls to our implementation */
#define malloc(size) mymalloc(size)
#define calloc(nmemb, size) mycalloc(nmemb,size)
#define free(ptr) myfree(ptr)
#define malloc_stats(void) mymalloc_stats(void)

#define BLOCK_SIZE sizeof(block_t)
#define MMAP_PAGE_SIZE 4096

#include "block.h"

/* Global allocator state: freelist head and usage statistics */
typedef struct {
  block_t* firstBlockOfMemory_head;   /* Head of linked list of all blocks */
  int totalBlocksAllocated;          /* Total blocks ever allocated via sbrk/mmap */
  int totalBlocksReused;              /* Count of allocations satisfied from freed blocks */
  int totalBytesLeftInUse;            /* Sum of used_memory across in-use blocks */
  int maximumByteAllocatedCount;     /* Peak total bytes in use at any point */
}MyMallocGlobals;


void *mymalloc(size_t size);
void *mycalloc(size_t nmemb, size_t size);
void  myfree(void *ptr);
void mymalloc_stats(void);

#endif
