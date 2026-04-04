#include <unistd.h>
#include <signal.h>
#include <ucontext.h>
#include <stdio.h>
#include <assert.h>
#include <unistd.h>
#include <dlfcn.h>

void setAlarm();
void setSignalSet(sigset_t *setp);
void enableInterrupt();
void interruptHandler(int sig, siginfo_t *siginf, void *contextInterrupted);
void addSignalHandler();
