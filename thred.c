#include <unistd.h>
#include <signal.h>
#include <ucontext.h>
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <unistd.h>
#include "circular_linked_list.h"

static const int SIGNAL_TYPE = SIGALRM;
ucontext_t contextA, contextB;
volatile sig_atomic_t currentContext = 0;
Thread *threadList = NULL;

void executeThread();
/*
 * sets the alarm
 */
static void setAlarm() {
    alarm(1);
}

/*
 * Takes a signal set pointer as argument and adds the SIGNAL_TYPE to it 
 */
static void setSignalSet(sigset_t *setp) {
  int ret;
  ret = sigemptyset(setp); // removes all the signals from the set
  assert(!ret);
  ret = sigaddset(setp, SIGNAL_TYPE);  // add the signal to the set
  assert(!ret);
  return;
}

/*
 * Enables receinving the signal interrupt only from the SIGNAL_TYPE
 */
void enableInterrupt() {
  int ret;
  sigset_t sigset; // struct for a signal set
  setSignalSet(&sigset);
  ret = sigprocmask(SIG_UNBLOCK, &sigset, NULL); // unblocks the signal in sigset
  assert(!ret);
}

void interruptHandler(int sig, siginfo_t *siginf, void *contextInterrupted) {
  int ret;
  ucontext_t *context = (ucontext_t*)contextInterrupted; // not used
  
  sigset_t mask;
  ret = sigprocmask(0, NULL, &mask); // gets the signals enabled
  assert(!ret);
  assert(sigismember(&mask, SIGALRM)); // checks if SIGALRM is enabled

  ucontext_t *newContext;
  threadList->context->uc_mcontext = context->uc_mcontext;  
 
  executeThread();
}

/*
 * adds the signal handler function to be executed when SIGNAL_TYPE is received
 */
void addSignalHandler() {
  int error;
  struct sigaction action; // infos about the behavior for when the signal is received
  action.sa_handler = NULL; // not using this because will use sa_sigaction
  action.sa_sigaction = interruptHandler; // assigns the interruptHandler to be the function run when the signal is recived
  error = sigemptyset(&action.sa_mask); // not needed
  assert(!error);
  action.sa_flags = SA_SIGINFO; // tells it to use sigaction instead of handler
  if (sigaction(SIGNAL_TYPE, &action, NULL)) { // adds the signalHandler 
    perror("Setting up signal handler");
    assert(0);
  }
  return;
}

void a() {
    for (int i = 0; i < 50; i++) {
      usleep(150000);
      printf("a %d", i);
      fflush(stdout);
    }
}
void b() {
    for (int i = 0; i < 10000; i++) {
      usleep(150000);
      printf("b %d", i);
      fflush(stdout);
    }
}

ucontext_t killThreadContext;
void executeThread() {
  threadList = threadList->next;
  setAlarm();
  if (threadList)
    setcontext(threadList->context);
  else
   printf("all threads finished");
}

void killThread() {
  Thread *threadAux = removeThread(threadList);
  executeThread();
}

void createThread(void(*func)(void)) {
  ucontext_t *newContext = (ucontext_t*)malloc(sizeof(ucontext_t));
  fflush(stdout);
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

int main() {
    enableInterrupt();
    addSignalHandler();
    setAlarm();
    
    getcontext(&killThreadContext);
    killThreadContext.uc_link = NULL;
    killThreadContext.uc_stack.ss_size =  2048 * 2048 * 8;
    killThreadContext.uc_stack.ss_sp = malloc(2048 * 2048 * 8);
    makecontext(&killThreadContext, killThread, 0);

    createThread(a);
    createThread(b);
    executeThread();

    return 0;
}
