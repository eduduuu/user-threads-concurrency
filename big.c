#include <stdio.h>

int main() {
  int a = 0;
  for (int i = 0; i < 100000; i++)
    for (int j = 0; j < 100000; j++)
      a = i + j;
  printf("Finished big calculation.\n");
  return 0;
}
