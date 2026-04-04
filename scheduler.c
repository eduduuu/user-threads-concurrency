#include <unistd.h>
#include <signal.h>
#include <ucontext.h>
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <unistd.h>
#include <string.h>
#include <dlfcn.h>
#include "circular_linked_list.h"
#include "signals.h"

static const int SIGNAL_TYPE = SIGALRM;
ucontext_t contextA, contextB;
volatile sig_atomic_t currentContext = 0;
Thread *threadList = NULL;

ucontext_t killThreadContext;
void executeThread() {
  threadList = threadList->next;
  setAlarm();
  if (threadList) {
    //printf("id: %d\n", threadList->id);
    setcontext(threadList->context);
  }
  else
   printf("all threads finished");
}

void killThread() {
  printf("Thread id: %d finished executing\n", threadList->id);
  Thread *threadAux = removeThread(threadList);
  executeThread();
}

void createThread(void(*func)(void)) {
  ucontext_t *newContext = (ucontext_t*)malloc(sizeof(ucontext_t));
  getcontext(newContext);
  newContext->uc_link = &killThreadContext;
  newContext->uc_stack.ss_size = 1024 * 1024 * 8;
  newContext->uc_stack.ss_sp = malloc(1024 * 1024 * 8);
  makecontext(newContext, func, 0);

  if (threadList == NULL) {
    threadList = createThreadList(newContext, 1, 1);
  } else {
    addThread(threadList, newContext, 1, 1);    
  }
}

void saveContext(ucontext_t *context) {
  threadList->context->uc_mcontext = context->uc_mcontext;  
}
void scanCommands() {
  while (1) {
      char file[256];
      read(1, file, 256);
      file[strcspn(file, "\n")] = 0;
        
      char command[256];
      if (file[0] != '\0') {
        sprintf(command, "gcc -fPIC -shared -o %s.so %s.c", file, file);
        system(command);

        char sharedFile[256];
        sprintf(sharedFile, "./%s.so", file);
        void *handle = dlopen(sharedFile, RTLD_LAZY);
        if (!handle) {
          fprintf(stderr, "%s\n", dlerror());
          return;
        }

        void (*func)() = dlsym(handle, "main");
        char *error = dlerror();
        if (error != NULL) {
          fprintf(stderr, "$s\n", error);
          return;
        }
        
        createThread(func);
        fflush(stdout);
      }
    }
}

void initializeScheduler() {
  enableInterrupt();
  addSignalHandler();
    
  getcontext(&killThreadContext);
  killThreadContext.uc_link = NULL;
  killThreadContext.uc_stack.ss_size =  2048 * 2048 * 8;
  killThreadContext.uc_stack.ss_sp = aligned_alloc(16, 2048 * 2048 * 8);
  makecontext(&killThreadContext, killThread, 0);
  
  createThread(scanCommands);
  executeThread();
}
