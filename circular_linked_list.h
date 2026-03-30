#include <stdlib.h>
#include <ucontext.h>

typedef enum State {
  RUNNING,
  BLOCKED,
  READY
    } State;

typedef struct Thread {
  ucontext_t *context;
  State state;
  struct Thread *next, *previous;
  int expectedTime, priority;
} Thread;

Thread* createThreadList(ucontext_t *context, int expectedTime, int priority);
void addThread(Thread *thread, ucontext_t *context, int expectedTime, int priority);
Thread* removeThread(Thread* thread);
Thread* findReadyThread(Thread* thread);
void print(Thread *thread);
