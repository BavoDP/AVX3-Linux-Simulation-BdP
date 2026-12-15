// CrossWorks Tasking Library.
//
// Copyright (c) 2008-2013 Rowley Associates Limited.
//
// This file may be distributed under the terms of the License Agreement
// provided with this software.
//
// THIS FILE IS PROVIDED AS IS WITH NO WARRANTY OF ANY KIND, INCLUDING THE
// WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.

#include "ctl.h"
#include "ctl_impl.h"

void
ctl_mutex_init(CTL_MUTEX_t *s)
{
  int enabled = ctl_global_interrupts_disable();
  s->lock_count = 0;
  s->locking_task = 0;
  if (enabled)
    ctl_global_interrupts_enable();
}

void
ctl_mutex_lock_uc(CTL_MUTEX_t *s)
{
  (void)ctl_mutex_lock(s, CTL_TIMEOUT_INFINITE, 0);
}

unsigned
ctl_mutex_lock_nb(CTL_MUTEX_t *s)
{
  return ctl_mutex_lock(s, CTL_TIMEOUT_NOW, 0);
}

unsigned
ctl_mutex_lock(CTL_MUTEX_t *s,
               CTL_TIMEOUT_t t,
               CTL_TIME_t timeout)
{  
  ctl_global_interrupts_disable();
  if (ctl_interrupt_count)
    ctl_handle_error(CTL_UNSUPPORTED_CALL_FROM_ISR);    
  if (s->locking_task == 0) 
    {
      s->lock_count = 1;       
      s->locking_task = ctl_task_executing;
      s->locking_task_priority = ctl_task_executing->priority;
      ctl_global_interrupts_enable();
      return 1;
    }
  else if (s->locking_task == ctl_task_executing)
    {
      s->lock_count++;             
      ctl_global_interrupts_enable();
      return 1;
    }
  else if (t == CTL_TIMEOUT_NOW)
    {
      ctl_global_interrupts_enable();
      return 0;
    }
  else
    {
      unsigned type = CTL_STATE_MUTEX_WAIT;
      switch (t)
        {
          case CTL_TIMEOUT_NONE:
            ctl_task_executing->timeout = 0;
            break;
          case CTL_TIMEOUT_ABSOLUTE:
            ctl_task_executing->timeout = timeout;
            type |= CTL_STATE_TIMER_WAIT;  
            break;
          case CTL_TIMEOUT_DELAY:
            ctl_task_executing->timeout = CTL_CURRENT_TIME + timeout;
            type |= CTL_STATE_TIMER_WAIT;  
            break;
        }         
      ctl_task_executing->wait_object = s;
      ctl_task_executing->wait_events = 0;
      ctl_task_executing->state = type; 
      if (ctl_task_executing->priority > s->locking_task->priority)
        {
          ctl_private_remove_from_task_list(s->locking_task);
          s->locking_task->priority = ctl_task_executing->priority;
          ctl_private_add_to_task_list(s->locking_task);
        }            
    }
  ctl_global_interrupts_enable();  
  ctl_private_reschedule_from_api_call();
  return ctl_task_executing->timeout_occured==0;
}

void 
ctl_mutex_unlock(CTL_MUTEX_t *s)
{  
  int enabled = ctl_global_interrupts_disable();
  if (ctl_interrupt_count)
    ctl_handle_error(CTL_UNSUPPORTED_CALL_FROM_ISR);    
  if (s->locking_task != ctl_task_executing || s->lock_count == 0)
    ctl_handle_error(CTL_MUTEX_UNLOCK_CALL_ERROR);
  s->lock_count--;
  if (s->lock_count == 0)    
    {
      CTL_TASK_t *t;
      unsigned pri = s->locking_task_priority;

      for (t=ctl_task_list; t; t=t->next)
        if (((t->state & ~1) == CTL_STATE_MUTEX_WAIT) && (t->wait_object == s))
          {
            t->state = CTL_STATE_RUNNABLE;    
            t->timeout_occured = 0;
            s->lock_count = 1;            
            s->locking_task = t;
            s->locking_task_priority = t->priority;            
            break;
          }
      if (!t)        
        s->locking_task = 0;
      if (pri != ctl_task_executing->priority)
        {
          ctl_private_remove_from_task_list(ctl_task_executing);
          ctl_task_executing->priority = pri;
          ctl_private_add_to_task_list(ctl_task_executing);
        }
    }  
  ctl_task_executing->timeout = CTL_CURRENT_TIME-1; // ensure a reschedule occurs
  if (enabled)
    ctl_global_interrupts_enable();
  ctl_private_reschedule_from_api_call();
}
