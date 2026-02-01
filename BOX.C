#include <stdio.h>
#include "dazzler.h"

main()
{
  int c;   /* current color            */
  int  n;   /* used to drive plotting   */
  int  s;
  int xb;
  int xe;
  int yb;
  int ye;   

  srand();
  dzopen();  /* enable the dazzler        */

  c = 1;
  for (n=0;n<32;n++)
  {
    dzbox(n,63-n,n,63-n,c);
    c++;
    if (c > 15) c = 1;
  }

  dzclear();
  n = 100;
  do
  {
    do
    {
      xb = (rand() % 64);
      xe = (rand() % 64);
      yb = (rand() % 64);
      ye = (rand() % 64);
    }
    while ((xb == xe) || (yb == ye));
    if (xb > xe)
    {
      s  = xe;
      xe = xb;
      xb = s;
    }
    if (yb > ye)
    {
      s  = ye;
      ye = yb;
      yb = s;
    }
    do
    {
      c  = rand() % 16;
    }
    while ((c == 0) || (c == 8));
    dzbox(xb,xe,yb,ye,c);
    n--;
  }
  while(n);

  dzclear();
  n = 100;
  do
  {
    do
    {
      xb = (rand() % 64);
      xe = (rand() % 64);
      yb = (rand() % 64);
      ye = (rand() % 64);
    }
    while ((xb == xe) || (yb == ye));
    if (xb > xe)
    {
      c  = xe;
      xe = xb;
      xb = c;
    }
    if (yb > ye)
    {
      c  = ye;
      ye = yb;
      yb = c;
    }
    do
    {
      c  = rand() % 16;
    }
    while ((c == 0) || (c == 8));
    dzboxfill(xb,xe,yb,ye,c);
    n--;
  }
  while(n);
  
  printf("Press any key to exit\n");  
  getchar();
  dzclose();
}

