#include <stdio.h>

int main() {
  int a = 0;
  for (int i = 0; i < 10000; i++)
    for (int j = 0; j < 10000; j++)
      a = i + j;
  printf("Finished small calculation.\n");
  return 0;
}
