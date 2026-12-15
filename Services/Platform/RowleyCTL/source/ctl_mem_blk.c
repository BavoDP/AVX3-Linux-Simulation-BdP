// CrossWorks Tasking Library.
//
// Copyright (c) 2004-2013 Rowley Associates Limited.
//
// This file may be distributed under the terms of the License Agreement
// provided with this software.
//
// THIS FILE IS PROVIDED AS IS WITH NO WARRANTY OF ANY KIND, INCLUDING THE
// WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.

#include "ctl.h"
#include "ctl_impl.h"

// Initialise a memory area
void ctl_memory_area_init(CTL_MEMORY_AREA_t *memory_area,
                          unsigned *memory,
                          unsigned block_size_in_words, // size of the memory block in words
                          unsigned num_blocks)
{
  unsigned i;  
  unsigned enabled = ctl_global_interrupts_disable();
  memory_area->head = memory;
  *(memory_area->head) = 0;
  for (i=1;i<num_blocks;i++)
    {
      unsigned *b = memory+(i*block_size_in_words);
      *b = (unsigned)*(memory_area->head);
      *(memory_area->head) = (unsigned)b;
    }
  memory_area->e = 0;
  if (enabled)
    ctl_global_interrupts_enable();
}

void ctl_memory_area_setup_events(CTL_MEMORY_AREA_t *m,
                                  CTL_EVENT_SET_t *e,
                                  CTL_EVENT_SET_t blockavailable)
{
  m->e = e;
  m->blockavailable = blockavailable;
  if (m->head)
    *e |= blockavailable;
}

// Allocate a free memory block 
// Returns the block or 0
unsigned *ctl_memory_area_allocate(CTL_MEMORY_AREA_t *memory_area)
{
  unsigned *b; 
  unsigned enabled = ctl_global_interrupts_disable();
  b = memory_area->head;
  if (b)    
    memory_area->head = (unsigned *)*b;
  if (memory_area->e && !memory_area->head)
    *(memory_area->e) &= ~(memory_area->blockavailable);
  if (enabled)
    ctl_global_interrupts_enable();
  return b;
}

// Return a memory block
void ctl_memory_area_free(CTL_MEMORY_AREA_t *memory_area,
                          unsigned *block)
{  
  unsigned enabled = ctl_global_interrupts_disable();
  int reschedule = memory_area->e && !memory_area->head;
  *block = (unsigned)(memory_area->head);
  memory_area->head = block;
  if (reschedule)
    {
      *(memory_area->e) |= memory_area->blockavailable;
      reschedule = ctl_private_events_schedule(memory_area->e);
      if (reschedule)
        if (ctl_interrupt_count == 0)
          ctl_task_executing->timeout = CTL_CURRENT_TIME-1; // ensure a reschedule occurs
        else
          ctl_reschedule_on_last_isr_exit |= 1;
    }
  if (enabled)
    ctl_global_interrupts_enable();
  if (reschedule && ctl_interrupt_count == 0)
    ctl_private_reschedule_from_api_call();
}
