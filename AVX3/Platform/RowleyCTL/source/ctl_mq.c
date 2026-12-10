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

#undef QUEUE_FN
#undef QUEUE_TYPE
#undef QUEUE_ELEMENT_TYPE
#ifdef BUILD_BYTE_QUEUE
#define QUEUE_FN(n) ctl_byte_queue_##n
#define QUEUE_TYPE CTL_BYTE_QUEUE_t
#define QUEUE_ELEMENT_TYPE unsigned char
#else
#define QUEUE_FN(n) ctl_message_queue_##n
#define QUEUE_TYPE CTL_MESSAGE_QUEUE_t
#define QUEUE_ELEMENT_TYPE void *
#endif

void
QUEUE_FN(init)(QUEUE_TYPE *m,
               QUEUE_ELEMENT_TYPE *queue,
               unsigned queue_size)
{  
  int enabled = ctl_global_interrupts_disable();
  m->q = queue;
  m->s = queue_size;
  m->front = m->n = 0;
  m->e = 0;
  if (enabled)
    ctl_global_interrupts_enable();
}

#define ctl_private_message_queue_is_full(MQ) (MQ->n==MQ->s)
#define ctl_private_message_queue_is_empty(MQ) (MQ->n==0)

void 
QUEUE_FN(setup_events)(QUEUE_TYPE *m, 
                       CTL_EVENT_SET_t *e, 
                       CTL_EVENT_SET_t notempty,
                       CTL_EVENT_SET_t notfull)
{
  int enabled = ctl_global_interrupts_disable();
  m->e = e;
  m->notempty = notempty;
  m->notfull = notfull;
  if (!ctl_private_message_queue_is_empty(m))
    *e |= notempty;
  if (!ctl_private_message_queue_is_full(m))
    *e |= notfull;
  if (enabled)
    ctl_global_interrupts_enable();
}

unsigned 
QUEUE_FN(num_free)(QUEUE_TYPE *m)
{
  unsigned n;
  int enabled = ctl_global_interrupts_disable();
  n = m->s-m->n;
  if (enabled)
    ctl_global_interrupts_enable();
  return n;
}

unsigned 
QUEUE_FN(num_used)(QUEUE_TYPE *m)
{
  unsigned n;
  int enabled = ctl_global_interrupts_disable();
  n = m->n;
  if (enabled)
    ctl_global_interrupts_enable();
  return n;
}

static unsigned
QUEUE_FN(private_join)(QUEUE_TYPE *m, QUEUE_ELEMENT_TYPE msg)
{  
  unsigned reschedule = 0;
  if (ctl_private_message_queue_is_empty(m))
    {          
      CTL_TASK_t *t;
      for (t=ctl_task_list; t; t=t->next)
        if (((t->state & ~1) == CTL_STATE_MESSAGE_QUEUE_RECEIVE_WAIT) && (t->wait_object == m))
          {               
            t->timeout_occured = 0;
            t->state = CTL_STATE_RUNNABLE;
            reschedule = 1;
            break;
          }
      if (m->e)
        {
          (*m->e) |= m->notempty;
          reschedule |= ctl_private_events_schedule(m->e);
        }
    }       
  m->q[(m->front+m->n)%(m->s)] = msg;
  m->n++;
  if (m->e && ctl_private_message_queue_is_full(m))
    (*m->e) &= ~(m->notfull);
  return reschedule;
}

static unsigned
QUEUE_FN(private_leave)(QUEUE_TYPE *m, QUEUE_ELEMENT_TYPE *message)
{
  unsigned reschedule = 0;
  if (ctl_private_message_queue_is_full(m))
    {
      CTL_TASK_t *t;
      for (t=ctl_task_list; t; t=t->next)
        if (((t->state & ~1) == CTL_STATE_MESSAGE_QUEUE_POST_WAIT) && (t->wait_object == m))
          {                
            t->timeout_occured = 0;
            t->state = CTL_STATE_RUNNABLE;
            reschedule = 1;
            break;
          }
      if (m->e)
        {
          (*m->e) |= m->notfull;
          reschedule |= ctl_private_events_schedule(m->e);
        }
    } 
  *message = m->q[m->front];  
  m->front = (m->front+1)%(m->s);
  m->n--;
  if (m->e && ctl_private_message_queue_is_empty(m))
    (*m->e) &= ~(m->notempty);
  return reschedule;
}

void
QUEUE_FN(post_multi_uc)(QUEUE_TYPE *mq, 
                        unsigned n,   
                        QUEUE_ELEMENT_TYPE *message)
{
  (void)QUEUE_FN(post_multi)(mq, n, message, CTL_TIMEOUT_INFINITE, 0);
}

unsigned 
QUEUE_FN(post_multi)(QUEUE_TYPE *mq, 
                     unsigned n,   
                     QUEUE_ELEMENT_TYPE *message, 
                     CTL_TIMEOUT_t t,
                     CTL_TIME_t timeout)
{   
  unsigned posted = 0;
  ctl_global_interrupts_disable();  
  if (ctl_interrupt_count)
    ctl_handle_error(CTL_UNSUPPORTED_CALL_FROM_ISR);  
  if (t == CTL_TIMEOUT_DELAY)
    {
      t = CTL_TIMEOUT_ABSOLUTE;
      timeout += CTL_CURRENT_TIME;
    }
  while (n)
    {
      while (ctl_private_message_queue_is_full(mq)) 
        {
          unsigned type = CTL_STATE_MESSAGE_QUEUE_POST_WAIT;
          switch (t)
            {
              case CTL_TIMEOUT_NONE:
                ctl_task_executing->timeout = 0;
                break;
              case CTL_TIMEOUT_ABSOLUTE:
                ctl_task_executing->timeout = timeout;
                type |= CTL_STATE_TIMER_WAIT;  
                break;
              case CTL_TIMEOUT_NOW:
                ctl_global_interrupts_enable();
                return posted;
                break;
            }         
          ctl_task_executing->timeout_occured = 0;
          ctl_task_executing->wait_object = mq;      
          ctl_task_executing->state = type; 
          ctl_global_interrupts_enable(); 
          ctl_private_reschedule_from_api_call(); 
          if (ctl_task_executing->timeout_occured)
            return posted;
          ctl_global_interrupts_disable();                  
        }
      QUEUE_FN(private_join)(mq, *message);  
      message++;
      n--;
      posted++;
    }
  ctl_task_executing->timeout = CTL_CURRENT_TIME-1; // ensure a reschedule occurs
 
  ctl_global_interrupts_enable(); 
  ctl_private_reschedule_from_api_call();  
  return posted;
}

void
QUEUE_FN(receive_multi_uc)(QUEUE_TYPE *mq, 
                           unsigned n,   
                           QUEUE_ELEMENT_TYPE *message)
{
  (void)QUEUE_FN(receive_multi)(mq, n, message, CTL_TIMEOUT_INFINITE, 0);
}

unsigned
QUEUE_FN(receive_multi)(QUEUE_TYPE *mq,
                        unsigned n,
                        QUEUE_ELEMENT_TYPE *message,
                        CTL_TIMEOUT_t t,
                        CTL_TIME_t timeout)
{    
  unsigned received = 0;
  ctl_global_interrupts_disable();  
  if (ctl_interrupt_count)
    ctl_handle_error(CTL_UNSUPPORTED_CALL_FROM_ISR);
  if (t == CTL_TIMEOUT_DELAY)
    {
      t = CTL_TIMEOUT_ABSOLUTE;
      timeout += CTL_CURRENT_TIME;
    }
  while (n)
    {
      while (ctl_private_message_queue_is_empty(mq)) 
        {
          unsigned type = CTL_STATE_MESSAGE_QUEUE_RECEIVE_WAIT;
          switch (t)
            {
              case CTL_TIMEOUT_NONE:
                ctl_task_executing->timeout = 0;
                break;
              case CTL_TIMEOUT_ABSOLUTE:
                ctl_task_executing->timeout = timeout;
                type |= CTL_STATE_TIMER_WAIT;  
                break;
              case CTL_TIMEOUT_NOW:
                ctl_global_interrupts_enable();
                return received;
                break;
            }       
          ctl_task_executing->wait_object = mq;          
          ctl_task_executing->state = type; 
          ctl_global_interrupts_enable(); 
          ctl_private_reschedule_from_api_call();  
          if (ctl_task_executing->timeout_occured)
            return received;
          ctl_global_interrupts_disable();                              
        }         
      QUEUE_FN(private_leave)(mq, message);  
      message++;
      n--;
      received++;
    }
  ctl_task_executing->timeout = CTL_CURRENT_TIME-1; // ensure a reschedule occurs
  
  ctl_global_interrupts_enable();
  ctl_private_reschedule_from_api_call();   
  return received;
}

unsigned 
QUEUE_FN(post_multi_nb)(QUEUE_TYPE *mq, 
                        unsigned n,
                        QUEUE_ELEMENT_TYPE *message)
{
  unsigned posted = 0;
  int enabled = ctl_global_interrupts_disable();  
  int reschedule = 0;
  while (n && !ctl_private_message_queue_is_full(mq)) 
    {     
      reschedule |= QUEUE_FN(private_join)(mq, *message);        
      message++;
      n--;
      posted++;
    }  
  if (ctl_interrupt_count == 0)
    ctl_task_executing->timeout = CTL_CURRENT_TIME-1; // ensure a reschedule occurs
  else
    ctl_reschedule_on_last_isr_exit |= reschedule;    
  if (enabled)
    ctl_global_interrupts_enable();
  if (ctl_interrupt_count == 0)
    ctl_private_reschedule_from_api_call();
  return posted;
}

unsigned
QUEUE_FN(receive_multi_nb)(QUEUE_TYPE *mq,
                           unsigned n,
                           QUEUE_ELEMENT_TYPE *message)
{  
  unsigned received = 0;
  int enabled = ctl_global_interrupts_disable();
  int reschedule = 0;
  while (n && !ctl_private_message_queue_is_empty(mq))
    {
      CTL_TASK_t *t = 0;
      reschedule |= QUEUE_FN(private_leave)(mq, message);
      message++;
      n--;
      received++;
    }
  if (ctl_interrupt_count == 0)
    ctl_task_executing->timeout = CTL_CURRENT_TIME-1; // ensure a reschedule occurs
  else
    ctl_reschedule_on_last_isr_exit |= reschedule;
  if (enabled)
    ctl_global_interrupts_enable();
  if (ctl_interrupt_count == 0)
    ctl_private_reschedule_from_api_call();
  return received;
}

unsigned
QUEUE_FN(post)(QUEUE_TYPE *mq,                
               QUEUE_ELEMENT_TYPE message, 
               CTL_TIMEOUT_t t,
               CTL_TIME_t timeout)
{
  return QUEUE_FN(post_multi)(mq, 1, &message, t, timeout);
}

void
QUEUE_FN(post_uc)(QUEUE_TYPE *mq,                
                  QUEUE_ELEMENT_TYPE message)
{
  (void)QUEUE_FN(post_multi)(mq, 1, &message, CTL_TIMEOUT_INFINITE, 0);
}

unsigned 
QUEUE_FN(receive)(QUEUE_TYPE *mq,                
                  QUEUE_ELEMENT_TYPE *message, 
                  CTL_TIMEOUT_t t,
                  CTL_TIME_t timeout)
{
  return QUEUE_FN(receive_multi)(mq, 1, message, t, timeout);
}

void
QUEUE_FN(receive_uc)(QUEUE_TYPE *mq,                
                     QUEUE_ELEMENT_TYPE *message)
{
  (void)QUEUE_FN(receive_multi)(mq, 1, message, CTL_TIMEOUT_INFINITE, 0);
}

unsigned 
QUEUE_FN(post_nb)(QUEUE_TYPE *mq,                
                  QUEUE_ELEMENT_TYPE message)
{
  return QUEUE_FN(post_multi_nb)(mq, 1, &message);
}

unsigned 
QUEUE_FN(receive_nb)(QUEUE_TYPE *mq,                
                     QUEUE_ELEMENT_TYPE *message)
{
  return QUEUE_FN(receive_multi_nb)(mq, 1, message);
}

