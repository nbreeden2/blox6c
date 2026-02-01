#include <stdio.h>
#include "dazzler.h"

main()
{
  int c;   /* current color            */
  int n;   /* used to drive plotting   */
  int x;
  int y;
  int r;
  srand();
  dzopen();  /* enable the dazzler        */

  c = 9;
  do
  {
    x = (rand() % 50) + 5;
    y = (rand() % 50) + 5;
/*    dzclear(); */
    r = (rand()%8)+4;
    for (n=0;n<r;n+=2)
    {
      dzcircle(x,y,n,BRIBLUE);
    }
    for (n=0;n<r;n+=2)
    {
      dzcircle(x,y,n,DIMBLUE);
    }
    for (n=0;n<r;n+=2)
    {
      dzcircle(x,y,n,BLACK);
    }
/*    if (++c > 15) c = 9; */
    printf("+");
  }
  while(1);
    
  printf("Press any key to exit\n");  
  getchar();
  dzclose();
}

