#ifndef BLOCK_H
#define BLOCK_H

/* Block metadata and allocator API. Uses sbrk for small allocations, mmap for large. */
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/mman.h>
#include <stdlib.h>

#define BLOCK_SIZE sizeof(block_t)
#define PAGE_SIZE 4096
#define BLOCK_FREE 1
#define BLOCK_IN_USE 0

typedef struct block{
  size_t size;           /* Allocated capacity */
  size_t used_memory;    /* Bytes currently in use (for stats) */
  void *data;            /* User payload, immediately after metadata */
  struct block* next;    /* Next block in linked list */
  int free;              /* BLOCK_FREE or BLOCK_IN_USE */
}block_t;

void* block_create(size_t size);
int block_set_free(block_t *block);
int block_is_free(block_t *block);
block_t* block_find_free(block_t* head, size_t size);
int block_set_zero(block_t *block);
block_t *block_find_from_data(block_t *head, void *data);
size_t block_size(block_t *block);
size_t block_update_used_memory(block_t *block, size_t used_mem);
void *block_get_data(block_t *block);
void block_print(block_t* block);

#endif