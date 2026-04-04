#include <unistd.h>
#include <signal.h>
#include <ucontext.h>
#include <stdio.h>
#include <assert.h>
#include <unistd.h>
#include <dlfcn.h>
#include "circular_linked_list.h"
#include "scheduler.h"

static const int SIGNAL_TYPE = SIGALRM;

/*
 * sets the alarm
 */
void setAlarm() {
    alarm(1);
}

/*
 * Takes a signal set pointer as argument and adds the SIGNAL_TYPE to it 
 */
void setSignalSet(sigset_t *setp) {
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
  saveContext(context);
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
  action.sa_flags = SA_SIGINFO | SA_RESTART; // tells it to use sigaction instead of handler
  if (sigaction(SIGNAL_TYPE, &action, NULL)) { // adds the signalHandler 
    perror("Setting up signal handler");
    assert(0);
  }
  return;
}
