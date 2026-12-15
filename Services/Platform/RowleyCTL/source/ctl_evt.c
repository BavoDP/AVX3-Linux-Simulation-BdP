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

void 
ctl_events_init(CTL_EVENT_SET_t *e,
                CTL_EVENT_SET_t set)
{
  int enabled = ctl_global_interrupts_disable();
  *e = set;
  if (enabled)
    ctl_global_interrupts_enable();
}

unsigned 
ctl_events_wait_uc(CTL_EVENT_WAIT_TYPE_t type,
                   CTL_EVENT_SET_t *eventSet,
                   CTL_EVENT_SET_t events)
{
  return ctl_events_wait(type, eventSet, events, CTL_TIMEOUT_INFINITE, 0);
}

unsigned 
ctl_events_wait_nb(CTL_EVENT_WAIT_TYPE_t type,
                            CTL_EVENT_SET_t *eventSet,
                            CTL_EVENT_SET_t events)
{
  return ctl_events_wait(type, eventSet, events, CTL_TIMEOUT_NOW, 0);
}

unsigned 
ctl_events_wait(CTL_EVENT_WAIT_TYPE_t type,
                CTL_EVENT_SET_t *eventSet,
                CTL_EVENT_SET_t events,
                CTL_TIMEOUT_t t, 
                CTL_TIME_t timeout)
{ 
  unsigned matched, waitNeeded;
  ctl_global_interrupts_disable();
  if (ctl_interrupt_count)
    ctl_handle_error(CTL_UNSUPPORTED_CALL_FROM_ISR);  
  matched = (*eventSet) & events;
  if (type == CTL_STATE_EVENT_WAIT_ANY || type == CTL_STATE_EVENT_WAIT_ANY_AC)
    waitNeeded = (matched == 0);
  else
    waitNeeded = (matched != events);
  if (waitNeeded)
    {           
      if (t == CTL_TIMEOUT_NOW)
        {          
          ctl_global_interrupts_enable();
          return 0;
        }
      else
        {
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
          ctl_task_executing->wait_object = eventSet;
          ctl_task_executing->wait_events = events;
          ctl_task_executing->state = type;
        }
    }
  else
    {     
      ctl_task_executing->wait_events = (*eventSet); // record pre auto clear value of eventSet
      if (type == CTL_STATE_EVENT_WAIT_ALL_AC || type == CTL_STATE_EVENT_WAIT_ANY_AC)
        (*eventSet) &= ~matched;
      ctl_global_interrupts_enable();
      return ctl_task_executing->wait_events;
    }                
  ctl_global_interrupts_enable();
  ctl_private_reschedule_from_api_call();
  if (ctl_task_executing->timeout_occured)
    return 0;
  else
    return ctl_task_executing->wait_events;
}

unsigned
ctl_private_events_schedule(CTL_EVENT_SET_t *eventSet)
{
  int reschedule = 0;
  CTL_TASK_t *t;
  for (t=ctl_task_list; t; t=t->next)
    {
      unsigned tstate = t->state & ~1;
      if ((tstate >= CTL_STATE_EVENT_WAIT_ALL) && (tstate <= CTL_STATE_EVENT_WAIT_ANY_AC) && (t->wait_object == eventSet))
        {
          unsigned waitNeeded;
          unsigned matched = (*eventSet) & t->wait_events;
          if (tstate == CTL_STATE_EVENT_WAIT_ANY || tstate == CTL_STATE_EVENT_WAIT_ANY_AC)
            waitNeeded = (matched == 0);
          else
            waitNeeded = (matched != t->wait_events);
          if (!waitNeeded)
            {
              t->timeout_occured = 0;
              t->wait_events = *eventSet; // record pre auto clear value of eventSet
              t->state = CTL_STATE_RUNNABLE; 
              reschedule = 1;
              if (tstate == CTL_STATE_EVENT_WAIT_ALL_AC || tstate == CTL_STATE_EVENT_WAIT_ANY_AC)
                {
                  (*eventSet) &= ~matched;                  
                  if ((*eventSet)==0)
                    break; // don't need to check for any other tasks
                }
            }     
        }    
    }
  return reschedule;
}

void 
ctl_events_set_clear(CTL_EVENT_SET_t *eventSet,
                     CTL_EVENT_SET_t set,
                     CTL_EVENT_SET_t clear)
{  
  int enabled = ctl_global_interrupts_disable();
  int reschedule = 0;
  *eventSet = (*eventSet | set) & ~clear;
  reschedule = ctl_private_events_schedule(eventSet);
  if (ctl_interrupt_count == 0)
    ctl_task_executing->timeout = CTL_CURRENT_TIME-1; // ensure a reschedule occurs
  else
    ctl_reschedule_on_last_isr_exit |= reschedule;
  if (enabled)
    ctl_global_interrupts_enable();
  if (ctl_interrupt_count == 0)
    ctl_private_reschedule_from_api_call();
}

void
ctl_events_pulse(CTL_EVENT_SET_t *eventSet,
                 CTL_EVENT_SET_t set_then_clear)
{
  int enabled = ctl_global_interrupts_disable();
  int reschedule = 0;
  *eventSet |= set_then_clear;
  reschedule = ctl_private_events_schedule(eventSet);
  *eventSet &= ~set_then_clear;
  if (ctl_interrupt_count == 0)
    ctl_task_executing->timeout = CTL_CURRENT_TIME-1; // ensure a reschedule occurs
  else
    ctl_reschedule_on_last_isr_exit |= reschedule;
  if (enabled)
    ctl_global_interrupts_enable();
  if (ctl_interrupt_count == 0)
    ctl_private_reschedule_from_api_call();  
}
