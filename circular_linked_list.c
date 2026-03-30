#include <stdlib.h>
#include <stdio.h>
#include "circular_linked_list.h"

Thread* createThreadList(ucontext_t *context, int expectedTime, int priority) {
  Thread *threadList = (Thread*)malloc(sizeof(Thread));
  threadList->context = context;
  threadList->state = READY;
  threadList->expectedTime = expectedTime;
  threadList->priority = priority;
  threadList->next = threadList;
  threadList->previous = threadList;

  return threadList;
}

void addThread(Thread *thread, ucontext_t *context, int expectedTime, int priority) {
  Thread *newThread = (Thread*)malloc(sizeof(Thread));
  newThread->context = context;
  newThread->state = READY;
  newThread->expectedTime = expectedTime;
  newThread->priority = priority;
  newThread->next = thread;
  newThread->previous = thread->previous;
  thread->previous = newThread;
  if (thread->next == thread)
    thread->next = newThread;
  printf("%ld /", newThread->context); 
  fflush(stdout);
}

Thread* removeThread(Thread* thread) {
  Thread *nextThread;
  if (thread->next == thread) {
    nextThread = NULL;
  }
  else {
    nextThread = thread->next;
    thread->previous->next = thread->next;
    thread->next->previous = thread->previous;
  }

  free(thread->context);
  free(thread);

  return nextThread;
}

Thread* findReadyThread(Thread* thread) {
  Thread *auxThread = thread->next;
  while (auxThread != thread) {
    if (auxThread->state == READY)
      return auxThread;
    auxThread = auxThread->next;
  }

  return NULL;
}

void print(Thread *thread) {
  Thread *threadAux = thread->previous;
  if (thread->context == thread->previous->context)
      printf("aaaaa");
  printf("ue%ld ", thread->context);
  do {
    printf("ue2 %ld ", threadAux->context);
    threadAux = threadAux->next;
    fflush(stdout);
  } while (threadAux != thread);
}
