#include <stdio.h>
/*#include "dazzler.h"*/

main()
{
  int c;   /* current color            */
  int n;   /* used to drive plotting   */

  dzopen();  /* enable the dazzler        */

  c = 9;
  do
  {
    for (n=0;n<64;n+=4)
    {
      dzline(0,0,63,n,c);
    }
    if (++c > 15) c = 9;
    for (n=0;n<64;n+=4)
    {
      dzline(63,63,0,n,c);
    }
    if (++c > 15) c = 9;
    for (n=0;n<64;n+=4)
    {
      dzline(63,0,0,n,c);
    }
    if (++c > 15) c = 9;
    for (n=0;n<64;n+=4)
    {
      dzline(0,63,63,n,c);
    }
    if (++c > 15) c = 9;
    printf("+");
  }
  while(1);
    
  printf("Press any key to exit\n");  
  getchar();
  dzclose();
}

