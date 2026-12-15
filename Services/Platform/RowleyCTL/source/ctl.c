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

CTL_TASK_t *ctl_task_list;            
CTL_TASK_t *ctl_task_executing;
unsigned char ctl_interrupt_count;
unsigned char ctl_reschedule_on_last_isr_exit;
#if !defined(CTL_EXTERNAL_TIME)
CTL_TIME_t ctl_current_time;
#endif
CTL_TIME_t ctl_timeslice_period = 0x7fffffff;
unsigned ctl_time_increment = 1;
CTL_TIME_t ctl_last_schedule_time;
void (*ctl_task_switch_callout)(CTL_TASK_t *);
 
void
ctl_private_add_to_task_list(CTL_TASK_t *t)
{
  if (!ctl_task_list)
    ctl_task_list = t;
  else if (ctl_task_list->priority < t->priority)
    {
      t->next = ctl_task_list;
      ctl_task_list = t;
    }
  else
    {
      CTL_TASK_t *prev = ctl_task_list;
      CTL_TASK_t *r = ctl_task_list->next;
      while (r && (r->priority >= t->priority))
        {
          prev=r;
          r=r->next;
        }
      prev->next = t;
      t->next = r;
    }      
}  

void
ctl_private_remove_from_task_list(CTL_TASK_t *task)
{
  if (ctl_task_list == task)
    ctl_task_list = ctl_task_list->next;
  else
    {
      CTL_TASK_t *prev=ctl_task_list;
      CTL_TASK_t *t=ctl_task_list->next;
      while (t && t!=task)
        {
          prev = t;
          t=t->next;
        }
      if (t)
        prev->next = t->next;      
    }
}
 
CTL_TASK_t *
ctl_private_reschedule(void)
{  
  CTL_TASK_t *t = ctl_task_list; 
  // find first (highest priority) runnable
  while (t && t->state != CTL_STATE_RUNNABLE)
    t = t->next;
  if (!t)
    ctl_handle_error(CTL_ERROR_NO_TASKS_TO_RUN);   
  if (t->priority == ctl_task_executing->priority &&
      ctl_task_executing->state == CTL_STATE_RUNNABLE)
    {
      // found a task of the same priority as the current and the current is runnable
      if ((long)(ctl_task_executing->timeout - CTL_CURRENT_TIME) <= 0) // current has used it's timeslice
        {
          // find the next (same priority) runnable task after ctl_task_executing
          CTL_TASK_t *t1 = ctl_task_executing->next;
          while (t1 && t1->priority == t->priority)
            if (t1->state == CTL_STATE_RUNNABLE)
              {
                t = t1;
                break;
              }
            else              
              t1 = t1->next;   
          if (ctl_task_executing == t)
            return 0;
        }
      else // current still has time left
        return 0;
    }   
  t->timeout = CTL_CURRENT_TIME+ctl_timeslice_period;
  ctl_task_executing->execution_time += CTL_CURRENT_TIME-ctl_last_schedule_time;
  ctl_last_schedule_time = CTL_CURRENT_TIME;  
  if (ctl_task_switch_callout)
    ctl_task_switch_callout(t);
  return t;
}

void 
ctl_task_reschedule(void)
{
  int enabled=ctl_global_interrupts_disable();
  if (!ctl_interrupt_count)
    ctl_task_executing->timeout = CTL_CURRENT_TIME-1;// ensure a reschedule occurs
  else 
    ctl_reschedule_on_last_isr_exit = 1;
  if (enabled)
    ctl_global_interrupts_enable();
  if (!ctl_interrupt_count)
    ctl_private_reschedule_from_api_call();
}  

void 
ctl_task_init(CTL_TASK_t *t,              
              unsigned char priority,
              const char *name)
{
  t->priority = priority;
  t->state = CTL_STATE_RUNNABLE;
  t->next = 0;
  t->execution_time = 0;
  t->thread_local_storage = ctl_private_get_thread_local_storage();
  t->name = name;  
  t->stack_start = ctl_private_get_stack_start();
  ctl_task_executing = ctl_task_list = t;
}  

void 
ctl_task_run(CTL_TASK_t *t,                               
             unsigned char priority,             
             void (*entrypoint)(void *),
             void *parameter,
             const char *name,                      
             unsigned stack_size_in_words,
             unsigned *stack,
             unsigned call_size_in_words) 
{
  int enabled;
  unsigned i;
  for (i=0;i<stack_size_in_words;i++)
    stack[i] = 0xcdcdcdcd;
  t->stack_pointer = stack + stack_size_in_words;
  t->priority = priority;
  t->state = CTL_STATE_RUNNABLE;
  t->next = 0;
  t->execution_time = 0;
  t->thread_local_storage = stack;
  t->name = name;
#ifdef CTL_TWO_STACKS
  ctl_private_init_registers(t, entrypoint, parameter, stack+call_size_in_words);
#else
  ctl_private_init_registers(t, entrypoint, parameter);
#endif
  t->stack_start = ctl_private_init_thread_local_storage(t);
  enabled = ctl_global_interrupts_disable();
  ctl_private_add_to_task_list(t);
  if (enabled)
    ctl_global_interrupts_enable();
  if (!ctl_interrupt_count)
    ctl_private_reschedule_from_api_call();
  else
    ctl_reschedule_on_last_isr_exit = 1;
}   

void
ctl_task_die(void)
{  
  ctl_global_interrupts_disable();
  if (ctl_interrupt_count)
    ctl_handle_error(CTL_UNSUPPORTED_CALL_FROM_ISR);  
  ctl_private_remove_from_task_list(ctl_task_executing);
  ctl_task_executing->state = CTL_STATE_SUSPENDED;
  ctl_global_interrupts_enable();
  ctl_private_reschedule_from_api_call();
}

void 
ctl_task_remove(CTL_TASK_t *task)
{  
  if (task == ctl_task_executing)
    {
      ctl_task_die();     
    }
  else 
    {
      int enabled = ctl_global_interrupts_disable();
      ctl_private_remove_from_task_list(task);
      if (enabled)
        ctl_global_interrupts_enable();
      if (!ctl_interrupt_count)
        ctl_private_reschedule_from_api_call();
      else
        ctl_reschedule_on_last_isr_exit = 1;
    }
}

void 
ctl_task_restore(CTL_TASK_t *task)
{
  int enabled = ctl_global_interrupts_disable();
  ctl_private_add_to_task_list(task);
  if (enabled)
    ctl_global_interrupts_enable();
  if (!ctl_interrupt_count)
    ctl_private_reschedule_from_api_call();
  else
    ctl_reschedule_on_last_isr_exit = 1;
}

unsigned char 
ctl_task_set_priority(CTL_TASK_t *task, 
                      unsigned char priority)
{
  int enabled = ctl_global_interrupts_disable();  
  unsigned char oldpriority = task->priority;
  ctl_private_remove_from_task_list(task);
  task->priority = priority;
  ctl_private_add_to_task_list(task);
  if (enabled)
    ctl_global_interrupts_enable();
  if (!ctl_interrupt_count)
    ctl_private_reschedule_from_api_call();
  else
    ctl_reschedule_on_last_isr_exit = 1;
  return oldpriority;
}

void 
ctl_timeout_wait(CTL_TIME_t timeout)
{
  ctl_global_interrupts_disable();
  if (ctl_interrupt_count)
    ctl_handle_error(CTL_UNSUPPORTED_CALL_FROM_ISR);
  ctl_task_executing->timeout = timeout;  
  ctl_task_executing->timeout_occured = 0;
  ctl_task_executing->wait_events = 0;
  ctl_task_executing->state = CTL_STATE_TIMER_WAIT;        
  ctl_global_interrupts_enable();
  ctl_private_reschedule_from_api_call();
}

void 
ctl_increment_tick_from_isr(void)
{
  CTL_TASK_t *t;
  int enabled = ctl_global_interrupts_disable();
#if defined(CTL_EXTERNAL_TIME)
  ctl_increment_external_time(ctl_time_increment);
#else
  ctl_current_time += ctl_time_increment;
#endif  
  for (t=ctl_task_list;t;t=t->next)
    if ((t->state & CTL_STATE_TIMER_WAIT) && ((long)(t->timeout - CTL_CURRENT_TIME) <= 0))
      {
        t->state = CTL_STATE_RUNNABLE;
        t->timeout_occured = 1;
        ctl_reschedule_on_last_isr_exit = 1;
      }
  if (!ctl_reschedule_on_last_isr_exit)
    ctl_reschedule_on_last_isr_exit = (long)(ctl_task_executing->timeout - CTL_CURRENT_TIME) <= 0;
  if (enabled)
    ctl_global_interrupts_enable();
}

#if !defined(__CROSSWORKS_ARM) || defined(CTL_EXTERNAL_TIME)
CTL_TIME_t
ctl_get_current_time(void)
{
  CTL_TIME_t t;
  int enabled = ctl_global_interrupts_disable();
  t = CTL_CURRENT_TIME;
  if (enabled)
    ctl_global_interrupts_enable();
  return t;
}
#endif

unsigned 
ctl_get_sleep_delay(void)
{
  unsigned delay = 0;
  CTL_TASK_t *t;
  int enabled = ctl_global_interrupts_disable();
  t = ctl_task_list;
  while (t)
    {
      if (t->state & CTL_STATE_TIMER_WAIT)
        {
          unsigned task_delay = t->timeout - CTL_CURRENT_TIME;
          if ((long)task_delay > 0 && (delay == 0 || task_delay < delay))
            delay = task_delay;
        }
      t = t->next;
    }
  if (enabled)
    ctl_global_interrupts_enable();
  return delay;
}

