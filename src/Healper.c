#include <stdio.h>
#include "Healper.h"

void Padding (char ch, int n)
{
  int i;

  for (i = 0; i < n; i++)
    putchar(ch);
}

int Max(int a, int b)
{
    return (a > b) ? a : b;
}
