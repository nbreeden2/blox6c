#include <stdio.h>
/*#include "dazzler.h"*/

main()
{
  int c;   /* current color            */
  int n;   /* used to drive plotting   */
  int x;
  int y;
  srand();
  dzopen();  /* enable the dazzler        */

  c = 9;
  do
  {
    x = rand() % 64;
    y = rand() % 64;
    dzclear();
    for (n=0;n<64;n+=2)
    {
      dzcircle(x,y,n,c);
    }
    if (++c > 15) c = 9;
    printf("+");
  }
  while(1);
    
  printf("Press any key to exit\n");  
  getchar();
  dzclose();
}

