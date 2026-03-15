#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/mman.h>
#include <stdlib.h>
#include <string.h>
#include "block.h"

/* Uses sbrk for requests under PAGE_SIZE; mmap for larger. Returns block with data pointer. */
void* block_create(size_t size) {
    if (size == 0) {return NULL;}
    else if (size + BLOCK_SIZE < PAGE_SIZE) {
        block_t* block = (block_t *)sbrk(BLOCK_SIZE + size);
        if(block == (void*)-1) {return NULL;}
        block->size = size;
        block->used_memory = size;
        block->data = (void*)block + BLOCK_SIZE;
        block->next = NULL;
        block->free = BLOCK_IN_USE;
        return block;
    }
    block_t* block = (block_t*)mmap(NULL, BLOCK_SIZE + size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if(block == MAP_FAILED) {return NULL;}
    block->size = size;
    block->data = (void*)block + BLOCK_SIZE;
    block->next = NULL;
    block->used_memory = size;
    block->free = BLOCK_IN_USE;
    return block;
}

int block_set_free(block_t *block) {
    if (block == NULL || block->free == BLOCK_FREE) {return 0;}
    block->free = BLOCK_FREE;
    return 1;
}

int block_is_free(block_t *block) {
    if (block == NULL) {return 0;}
    return block->free == BLOCK_FREE;
}

/* First-fit search for a free block with size >= requested. */
block_t* block_find_free(block_t* head, size_t size) {
   if(head == NULL) {return NULL;}
   block_t *current_block = head;
   while(current_block != NULL) {
        if(current_block->free == BLOCK_FREE && current_block->size >= size) {
            return current_block;
        }
        current_block = current_block->next;
    }
    return NULL;
}

int block_set_zero(block_t *block) {
    if (block == NULL) {return 0;}
    memset(block->data, 0, block->size);
    return 1;
}

/* Locates block whose data pointer matches the given ptr. */
block_t *block_find_from_data(block_t *head, void *data) {
    if(head == NULL || data == NULL) {return NULL;}
    block_t *current_block = head;
    while(current_block != NULL) {
        if(current_block->data == data) {
            return current_block;
        }
        current_block = current_block->next;
    }
    return NULL;
}

size_t block_size(block_t *block) {
    if (block == NULL) {return 0;}
    return block->size;
}

/* Updates used_memory; returns previous value (for stats). */
size_t block_update_used_memory(block_t *block, size_t used_mem) {
    if(block == NULL) {return 0;}
    size_t old_mem = block->used_memory;
    block->used_memory = used_mem;
    return old_mem;
}

void *block_get_data(block_t *block) {
    if(block == NULL) {return NULL;}
    return block->data;
}

void block_print(block_t* block) {
    if (block == NULL) {
        printf("Block is NULL\n");
        return;
    }
    printf("Block size: %zu, Block data address: %p, Block free: %d\n", block->size, block->data, block->free);
}