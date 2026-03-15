# Dynamic Memory Allocator

A custom implementation of `malloc`, `calloc`, and `free` in C. Uses only system calls (`sbrk` and `mmap`) — no standard library allocator.

## What it does

- **malloc(size)** — Allocates memory. Reuses freed blocks when possible (first-fit), otherwise requests new memory from the OS.
- **calloc(nmemb, size)** — Allocates `nmemb * size` bytes and zeroes them.
- **free(ptr)** — Marks the block as free so it can be reused.
- **malloc_stats()** — Prints allocator statistics (blocks allocated, reused, bytes in use, peak usage).

## How it works

Blocks are stored in a linked list. Each block has metadata (size, used bytes, free/in-use flag) followed by the user data. Small allocations use `sbrk` to grow the heap; large ones (≥ 4KB) use `mmap` to get separate pages. When you free memory, the block stays in the list but is marked free; the next `malloc` can reuse it if it fits.

## Files

| File | Purpose |
|------|---------|
| `mymalloc.h` | Macros that redirect `malloc`/`calloc`/`free` to our implementation; struct for stats |
| `mymalloc.c` | Implementation of `mymalloc`, `mycalloc`, `myfree`, `malloc_stats` |
| `block.c` / `block.h` | Block creation, freelist search, free/in-use tracking |
| `test.c` | Simple tests for basic functionality |

## Build and run

```bash
gcc -o test test.c mymalloc.c block.c
./test
```

To use the allocator in your own program, include `mymalloc.h` first (before any headers that use malloc), then link with `mymalloc.c` and `block.c`.
