/* Custom allocator: uses sbrk/mmap only (no stdlib malloc). Block logic in block.c */
#include <stdio.h>
#include <unistd.h>
#include "mymalloc.h"
#include "block.h"
#include <string.h>

MyMallocGlobals gAllocator = {0};

static block_t* head;

/* Allocates from freelist if possible, else creates new block via block_create. */
void* mymalloc(size_t s){
	if(s == 0) {return NULL;}
	if(gAllocator.firstBlockOfMemory_head == NULL) {
		block_t *head = block_create(s);
		if(head == NULL) {return NULL;}
		gAllocator.firstBlockOfMemory_head = head;
		gAllocator.totalBlocksAllocated = 1;
		gAllocator.maximumByteAllocatedCount = s;
		gAllocator.totalBytesLeftInUse = s;
		return head->data;
	} else {
		block_t *free_block = block_find_free(gAllocator.firstBlockOfMemory_head, s);
		if(free_block == NULL) {
			block_t *new_block = block_create(s);
			if(new_block == NULL) {return NULL;}
			block_t *current_block = gAllocator.firstBlockOfMemory_head;
			while(current_block->next != NULL) {
				current_block = current_block->next;
			}
			current_block->next = new_block;
			gAllocator.totalBlocksAllocated += 1;
			gAllocator.totalBytesLeftInUse += s;
			if(gAllocator.totalBytesLeftInUse > gAllocator.maximumByteAllocatedCount) {
				gAllocator.maximumByteAllocatedCount = gAllocator.totalBytesLeftInUse;
			}
		
			return new_block->data;
		}
		block_update_used_memory(free_block, s);
		gAllocator.totalBlocksReused +=1;
		gAllocator.totalBytesLeftInUse += s;


		return free_block->data;
	}
	
}

/* Allocates nmemb*size bytes and zeroes them. */
void* mycalloc(size_t nmemb, size_t s){
	if(nmemb == 0 || s == 0) {return NULL;}
	size_t total_size = nmemb*s;
	void *data = mymalloc(total_size);
	if(data == NULL) {return NULL;};
	memset(data, 0, total_size);
	return data;
}

/* Marks block as free; updates totalBytesLeftInUse. No coalescing. */
void myfree(void *ptr){
	if(ptr == NULL) {return;}
	block_t *block_to_free = block_find_from_data(gAllocator.firstBlockOfMemory_head, ptr);
	if(!block_to_free) {return;}
	block_set_free(block_to_free);
	size_t mem_freed = block_update_used_memory(block_to_free, 0);
	gAllocator.totalBytesLeftInUse = gAllocator.totalBytesLeftInUse - mem_freed;
	return;
}

/* Prints allocator statistics to stdout. */
void mymalloc_stats(void){
	printf("malloc_stats() called:\n");
  printf("totalBlocksAllocated=%d\n",gAllocator.totalBlocksAllocated);
  printf("totalBlocksReused=%d\n",gAllocator.totalBlocksReused);
  printf("totalBytesLeftInUse=%d\n",gAllocator.totalBytesLeftInUse);
  printf("maximumByteAllocatedCount=%d\n",gAllocator.maximumByteAllocatedCount);
}
