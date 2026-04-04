#include <ucontext.h>
#include "signals.h"

void executeThread();
void killThread();
void createThread(void(*func)(void));
void saveContext(ucontext_t *context);
void initializeScheduler();
