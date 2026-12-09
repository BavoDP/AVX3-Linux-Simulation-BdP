// Copyright (c) 2004-2013 Rowley Associates Limited.
//
// This file may be distributed under the terms of the License Agreement
// provided with this software.
//
// THIS FILE IS PROVIDED AS IS WITH NO WARRANTY OF ANY KIND, INCLUDING THE
// WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.

// Test byte queues

#include <ctl_api.h>
#include <string.h>

CTL_TASK_t main_task, post_task, receive_task; // task blocks

CTL_BYTE_QUEUE_t bq;
#define QSIZE 10
unsigned char queue[QSIZE]; // the message queue characters

CTL_EVENT_SET_t e; // event to wait for not full/empty 
#define NOTFULL (1<<0)
#define NOTEMPTY (1<<1)

#define CALLSTACKSIZE 16 // this is only required for AVR builds
#define STACKSIZE (32+CTL_CPU_STATE_WORD_SIZE)
unsigned post_task_stack[STACKSIZE];
unsigned receive_task_stack[STACKSIZE];

void 
post_task_code(void *p)
{  
  unsigned char v=0;
  while (1)
    {                  
      ctl_events_wait(CTL_EVENT_WAIT_ANY_EVENTS, &e, NOTFULL, 0, 0);
      ctl_byte_queue_post_nb(&bq, v);
      v++;
    }  
}

void 
receive_task_code(void *p)
{  
  unsigned char v=0;
  while (1)
    {                  
      ctl_events_wait(CTL_EVENT_WAIT_ANY_EVENTS, &e, NOTEMPTY, 0, 0);
      ctl_byte_queue_receive_nb(&bq, &v);
      v++;
    }  
}

void
ctl_handle_error(CTL_ERROR_CODE_t e)
{
  while (1);
}

int main(void)
{
  ctl_board_init();
  ctl_task_init(&main_task, 255, "main");
  ctl_start_timer(ctl_increment_tick_from_isr);
  ctl_byte_queue_init(&bq, queue, QSIZE);
  ctl_byte_queue_setup_events(&bq, &e, NOTEMPTY, NOTFULL);
  ctl_task_run(&post_task, 2, post_task_code, 0, "post_task", STACKSIZE, post_task_stack, CALLSTACKSIZE);
  ctl_task_run(&receive_task, 1, receive_task_code, 0, "receive_task", STACKSIZE, receive_task_stack, CALLSTACKSIZE);
  ctl_task_set_priority(&main_task, 0);
  while (1)
    {         
      ;
    }
  return 0;
}
