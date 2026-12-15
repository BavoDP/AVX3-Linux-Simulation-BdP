// CrossWorks Tasking Library.
//
// Copyright (c) 2004-2013 Rowley Associates Limited.
//
// This file may be distributed under the terms of the License Agreement
// provided with this software.
//
// THIS FILE IS PROVIDED AS IS WITH NO WARRANTY OF ANY KIND, INCLUDING THE
// WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.

#ifndef CrossWorks_Tasking_Library_Private
#define CrossWorks_Tasking_Library_Private

#ifdef __cplusplus
extern "C" {
#endif

// return the start of the main task stack
unsigned *
ctl_private_get_stack_start(void);

// return the start of the main task thread local storage area
unsigned *
ctl_private_get_thread_local_storage(void);

// sets the task stack so that entrypoint will execute with parameter and initialises thread local storage
void 
ctl_private_init_registers(CTL_TASK_t *t, 
                           void (*entrypoint)(void *),
                           void *parameter                                                                                                              
#ifdef CTL_TWO_STACKS
                           ,unsigned *call_stack);
#else
                           );
#endif

// initialises thread local storage and returns the address after the last tls entry
unsigned *
ctl_private_init_thread_local_storage(CTL_TASK_t *t);

// switch to new task context or leave alone
CTL_TASK_t * 
ctl_private_switch_context(void);

// reschedule from an api call
void
ctl_private_reschedule_from_api_call(void);

// add task to the task list
void
ctl_private_add_to_task_list(CTL_TASK_t *t);

// remove a task from the task list
void
ctl_private_remove_from_task_list(CTL_TASK_t *task);

// schedule tasks waiting for the given eventset
unsigned
ctl_private_events_schedule(CTL_EVENT_SET_t *eventSet);

#ifdef __cplusplus
}
#endif

#endif
