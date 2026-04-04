#include <unistd.h>
#include <ucontext.h>
#include <assert.h>
#include <unistd.h>
#include <dlfcn.h>
#include "circular_linked_list.h"
#include "scheduler.h"
#include "signals.h"

int main() {
  initializeScheduler();
  return 0;
}
