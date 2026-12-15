// CrossWorks Tasking Library.
//
// Copyright (c) 2004-2013 Rowley Associates Limited.
//
// This file may be distributed under the terms of the License Agreement
// provided with this software.
//
// THIS FILE IS PROVIDED AS IS WITH NO WARRANTY OF ANY KIND, INCLUDING THE
// WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.

#include <__libc.h>
#include "ctl.h"

typedef enum
{
  CTL_LIBC_MUTEX_HEAP = (1<<0),
  CTL_LIBC_MUTEX_PRINTF = (1<<1),
  CTL_LIBC_MUTEX_SCANF = (1<<2),
  CTL_LIBC_MUTEX_DEBUG_IO = (1<<3)
}
CTL_LIBC_MUTEX_BITS;

CTL_EVENT_SET_t ctl_libc_mutex = CTL_LIBC_MUTEX_HEAP | CTL_LIBC_MUTEX_PRINTF | CTL_LIBC_MUTEX_SCANF | CTL_LIBC_MUTEX_DEBUG_IO;

void 
__heap_lock(void)
{
  if (ctl_task_executing)
    ctl_events_wait(CTL_EVENT_WAIT_ANY_EVENTS_WITH_AUTO_CLEAR, &ctl_libc_mutex, CTL_LIBC_MUTEX_HEAP, 0, 0);
}

void 
__heap_unlock(void)
{
  if (ctl_task_executing)
    ctl_events_set_clear(&ctl_libc_mutex, CTL_LIBC_MUTEX_HEAP, 0);
}

void 
__printf_lock(void)
{
  if (ctl_task_executing)
    ctl_events_wait(CTL_EVENT_WAIT_ANY_EVENTS_WITH_AUTO_CLEAR, &ctl_libc_mutex, CTL_LIBC_MUTEX_PRINTF, 0, 0);
}

void 
__printf_unlock(void)
{
  if (ctl_task_executing)
    ctl_events_set_clear(&ctl_libc_mutex, CTL_LIBC_MUTEX_PRINTF, 0);
}

void 
__scanf_lock(void)
{
  if (ctl_task_executing)
    ctl_events_wait(CTL_EVENT_WAIT_ANY_EVENTS_WITH_AUTO_CLEAR, &ctl_libc_mutex, CTL_LIBC_MUTEX_SCANF, 0, 0);
}

void 
__scanf_unlock(void)
{
  if (ctl_task_executing)
    ctl_events_set_clear(&ctl_libc_mutex, CTL_LIBC_MUTEX_SCANF, 0);
}

// debugio runs at max priority to stop debugio host timeout
static
unsigned char debug_io_lock_previous_priority;

void 
__debug_io_lock(void)
{
  if (ctl_task_executing)
    {
      ctl_events_wait(CTL_EVENT_WAIT_ANY_EVENTS_WITH_AUTO_CLEAR, &ctl_libc_mutex, CTL_LIBC_MUTEX_DEBUG_IO, 0, 0);
      debug_io_lock_previous_priority = ctl_task_set_priority(ctl_task_executing, 255);
    }
}

void 
__debug_io_unlock(void)
{
  if (ctl_task_executing)
    {
      ctl_events_set_clear(&ctl_libc_mutex, CTL_LIBC_MUTEX_DEBUG_IO, 0);
      ctl_task_set_priority(ctl_task_executing, debug_io_lock_previous_priority);
    }
}
