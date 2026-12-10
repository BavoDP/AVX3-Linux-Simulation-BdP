// Rowley CrossWorks, runtime support.
//
//  Copyright (c) 2001-2025 Rowley Associates Limited.
//
// This file may be distributed under the terms of the License Agreement
// provided with this software.
//
// THIS FILE IS PROVIDED AS IS WITH NO WARRANTY OF ANY KIND, INCLUDING THE
// WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.

#include "stdlib.h"
#include "string.h"
#include "__libc.h"

#if defined(__CROSSWORKS_ARM) || defined(__SES_ARM) || defined(__SES_RISCV)

void *calloc(size_t nobj, size_t size)__attribute__((weak));
void *malloc(size_t size)__attribute__((weak));
void free(void *addr)__attribute__((weak));
void *realloc(void *p, size_t size)__attribute__((weak));
void *aligned_alloc(size_t __alignment, size_t size)__attribute__((weak));

#endif

typedef struct heap_tag
{
  struct heap_tag *next;
  unsigned size;
} heap_t;

extern heap_t __heap_start__;
static heap_t *heap = &__heap_start__;

#define HEAP_CHUNK_SIZE  16   /* Must be a power of two. */
#define ADDADR(x,n)  ((void *)((unsigned char *)(x)+(n)))

#if defined(__CROSSWORKS_ARM) || defined(__SES_ARM) || defined(__SES_RISCV)
extern char __heap_end__[];
static size_t
raw_heap_size(void)
{
  return __heap_end__ - (char *)&__heap_start__;
}
static int
in_heap(void *addr)
{  
  return addr >= (void*)&__heap_start__ && addr <= (void*)__heap_end__;
}
#endif

void *
calloc(size_t nobj, size_t size)
{
  size_t arrsize = nobj * size;
  void *m = malloc(arrsize);
  if (m)
    memset(m, 0, arrsize);
  return m;
}

void *
malloc(size_t size)
{          
  heap_t *p, *q, *best;
  unsigned best_size;    

#if defined(__CROSSWORKS_ARM) || defined(__SES_ARM) || defined(__SES_RISCV)
  // Protect against small heaps requested by the user/IDE.
  if (raw_heap_size() <= HEAP_CHUNK_SIZE)
    return 0;
#endif

  __heap_lock();

  /* Round up to a multiple of HEAP_CHUNK_SIZE and account for size word. */
  size = (size + sizeof(unsigned) + HEAP_CHUNK_SIZE-1) & (unsigned)(-HEAP_CHUNK_SIZE);

  /* Find first block that could satisfy request. */
  p = heap;
  q = 0;

  /* No best-fit block. */
  best_size = ~0U;
  best = 0;

  /* Search for best-fit block. */
  while (p)
    {

      /* Check whether block is correct size. */
      if (p->size == size)
        {
          /* Exact fit - remove block from the free list. */
          if (q)
            q->next = p->next;
          else
            heap = p->next;

          /* Short-cut return. */
          *((unsigned *)p) = size;
                __heap_unlock();
          return ((char *)p) + sizeof(unsigned);
        }

      /* Check whether block can be split. */
      else if (p->size > size && p->size < best_size)
        {
          best = p;
          best_size = p->size;
        }

      /* Consider next block. */
      q = p;
      p = p->next;
    }

  /* Block must be split; take free memory from top of block. */
  if (best)
    {
      best->size -= size;
      p = ADDADR(best, best_size - size);
      *((unsigned *)p) = size;  
      //memset((char*)p+sizeof(unsigned), 0xAE, size-2);
      __heap_unlock();
      return ((char *)p) + sizeof(unsigned);
    }
  else
    {
      __heap_unlock();
      return 0;
    }
}

static void
free2(void *addr)
{
  heap_t *p, *rover, *prev;
  unsigned size;  

  __heap_lock();

  /* Adjust backwards to actual memory block origin. */
  addr = ((char *)addr) - sizeof(unsigned);

  /* Recover size */
  size = *((unsigned *)addr);
  
  if (addr)
    {
      //memset(addr, 0xFE, size);  

      /* Deallocated onto non-existent heap? */
      if (heap == 0)
        {
          /* Yes, add this floating block to the heap. */
          heap = addr;
          heap->next = 0;
          heap->size = size;
        }
      else
        {
          /* Search for block adjacent to p, but with lower address. */
          p = addr; rover = heap; prev = 0;
          while (rover && rover < (heap_t *)addr)
            {
              prev = rover; rover = rover->next;
            }

          /* Check for double-dispose of a pointer. */
          /* For efficiency, this could be removed. */
          #if 0
          if ((rover = addr) ||
              prev & (DIFADR(addr, ADDADR(prev, prev->size)) < 0))
            HALT(DOUBLEDISPOSE);
          END;
          #endif

          /* Return block to free list */
          p->next = rover;
          p->size = size;
          if (prev)
            prev->next = p;
          else
            heap = p;

          /* See if can join with block to right. */
          if (rover && (ADDADR(p, size) == rover))
            {
              p->size += rover->size;
              p->next = rover->next;
            }

          /* See if can join with block to left. */
          if (prev && ADDADR(prev, prev->size) == p)
            {
              prev->size += p->size;
              prev->next = p->next;
            }
        }
    }
  __heap_unlock();
}

void *
realloc(void *p, size_t size)
{
  /* Allocate area of requested size. */
  void *pp = malloc(size);
  
  /* If no memory, keep existing block and indicate failure to reallocate. */
  if (pp == 0)
    return pp;

  /* Copy existing block if we were given one. */
  if (p)
    {
      /* Recover size */
      size_t existing_size = ((unsigned *)p)[-1]; // fixme could be an aligned block

      /* Limit size to copy. */
      if (existing_size < size)
        size = existing_size;

      /* Make copy of data. */
      memcpy(pp, p, size);

      /* And we're done with the original block. */
      free(p);
    }

  /* Return newly allocated block. */
  return pp;
}

#define align_up(num, align) (((num) + ((align) - 1)) & ~((align) - 1))

void *aligned_alloc(size_t align, size_t size)
{
  void *ptr = NULL;
  if (!(align & (align - 1)) && align && size)
    {    
      // allocate space to store the malloced pointer and the aligned size  
      void * p = malloc(size + sizeof(unsigned) + (align - 1));
      if (p)
        { 
          ptr = (void *)align_up(((unsigned)p + sizeof(unsigned)), align);          
          // store the malloced pointer behind the aligned pointer - mark it odd so free can differentiate
          *((unsigned *)ptr - 1) = (unsigned)(p)|1;
        }
    }
  return ptr;
}

void free(void *ptr)
{
  if (ptr == 0)
    return;

#if defined(__CROSSWORKS_ARM) || defined(__SES_ARM) || defined(__SES_RISCV)
  if (!in_heap(ptr))
    return;
#endif

  unsigned p = *((unsigned *)ptr - 1);
  if (p & 1)
    {
      p &= ~1; 
      free2((void *)p);
    }
  else
    free2(ptr);
}
