#include <stdio.h>
#include "dazzler.h"
#include "vt100.h"

main()
{
  int  c;   /* current color            */
  int  n;   /* used to drive plotting   */
  int  x;
  int  y;
  int  r;
  char k;   /* get key from keyboard */
  int lp;   /* loop control flag */
  int s1;   /* used to set the random seed */
  int s2;
  int s3;
        
  lp = 1;   /* rain will fall until lp==0 */

  /* implements the "better quality" generator from page 48 */
  /* get some hopefully somewhat random values from memory  */
  s1 = (peek(425) * 256) + peek(206);
  s2 = (peek(800) * 256) + peek(499);
  s3 = (peek(645) * 256) + peek(3033);
  /* randomize the initial root */
  nrand(-1,s1,s2,s3);
  /* now randomize the random root based on user interaction */
  nrand(0,"Please wait a bit then press ENTER\n");
  getchar(); /* must manually remove the ENTER from the buffer */

  cls();  /* clear the screen & home the cursor */
  sattrib(BOLD);
  printf("Welcome to Rain Version 2\n\n");
  sattrib(RESET);
  printf("While running press\n");
  printf("  x to exit the program\n");
  printf("  c to clear the screen\n");

  dzopen();  /* enable the dazzler        */

  do
  {
    x = (nrand(1) % 50) + 5;
    y = (nrand(1) % 50) + 5;
    r = (nrand(1) %  8) + 4;

    do  /* get a random color */
    {
      c = (nrand(1) % 15);
    }
    while ((c == 0) || (c == 8));  /* don't allow black */

    for (n=0; n<r; n+=2)
    {
      dzcircle(x,y,n,c);
    }

    if (kbhit())
    {
      k = getchar();
      if ((k == 'x') || (k == 'X')) { lp=0; }
      if ((k == 'c') || (k == 'C')) { dzclear(); }
    }
  }
  while(lp);

  dzclose();
  printf("\n\nThat's all folks!\n");  
}

