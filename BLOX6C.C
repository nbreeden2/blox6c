#include <stdio.h>
/*
Dazzler Demo - Plots line segments
 December, 2025 - Neil Breeden\n
 retrotechrenoot@gmail.com\n\n
*/

/* Smaller values of CLEARVALUE will clear the screen more often
   Suggest to keep it between 32700 and 32767 (it's a signed int) */
#define CLEARVALUE 32500

/* 
Too build using BDSC
  cc blox6c
  clink blox6c dazzler vt100
Notes:
  dazzler.crl and vt100.crl should be in the same user/drive as blox6c.c
*/

/* define USEPIO4 if you want to use the PIO4 as a display */
/*#define USEPIO4    TRUE*/  /* if defined plot x,y,c,q on PIO-4 */
/*#define PIO4PORT   0x80*/  /* base port for the PIO-4 */

main()
{
  int  x;   /* current x pixel location    */
  int  y;   /* current y pixel location    */
  int  c;   /* current color               */
  int  n;   /* used to drive plotting      */
  int  w;   /* flag to clear background    */
  int  l;   /* while true keep looping     */
  char k;   /* byte read from the keyboard */
  int  p;   /* number of passes            */
  int  q;   /* pass trigger */
  int bc;   /* background color override   */
  int ct;   /* count number of lines plotted */
  
  cls();  /* VT100 library - clear screen & home cursor */
  displayTitle();
  
  srand(0);  /* randomize the rand() root */

  dzopen();  /* enable the dazzler        */

  /* and now we do something */
  x  = rand() % 32;  /* 0 to 31 or 32 positions */
  y  = rand() % 32;  /* 0 to 31 or 32 positions */
  c  = (rand() % 8) + 8;
  dzbackground(c & 0x07);

  l  =  1; /* loop until X is pressed */
  p  =  0; /* we haven't plotted a pixel yet */
  q  =  3; /* initial line length */
  bc = -1; /* -1=rand colors */
  ct = 0;
  
  do
  {
    if (p == 0)
    {
      w = rand();
      n = w % 6;
    }
    p++;
    if (p == q)
    {
      p = 0;
      if (w > CLEARVALUE)
      {
        if (bc > -1)
        {
          dzbackground(bc); /* dzclear(); */
        }
        else
        {
          dzbackground(c & 0x07); /* dzclear(); */
        }
      }
    }

    switch(n)
    {
      case 0:  x++; break;
      case 1:  x--; break;
      case 2:  y++; break;
      case 3:  y--; break;
      case 4:  c++; break;
      case 5:  c--; break;
    }

    x &= 0x1F;  /* if (x>31) x=31; */
    y &= 0x1F;  /* if (y>31) y=31; */
    if (c>15) c=(rand() % 8) + 8;
    if (c< 8) c=(rand() % 8) + 8;

#ifdef USEPIO4
    /* Display x,y,c and q on the PIO-4 LEDs */
    outp(PIO4PORT  ,255-x); /* invert as 0=LED on */
    outp(PIO4PORT+1,255-y);
    outp(PIO4PORT+2,255-c);
    outp(PIO4PORT+3,255-(q + (bc * 16)));
    ct++;
    outp(0xFF,255-ct);
#endif

    dzsetpixel(   x,   y,c);  /* upper left  quad */
    dzsetpixel(63-x,63-y,c);  /* lower right quad */
    dzsetpixel(63-x,   y,c);  /* lower left  quad */
    dzsetpixel(   x,63-y,c);  /* upper right quad */

    if (kbhit())
    {
      k = getchar();
      if ((k == 'x') || (k == 'X')) { l=0; }
      if ((k == 'h') || (k == 'H')) { displayTitle(); }
      if (k == '.')
      {
        if (bc < 15)
        {
          bc++;
          if (bc > -1)
          {
            printf("Fixed background Color = %d\n",bc);
            dzbackground(bc); /* dzclear(); */
          }
          else
          {
            dzbackground(c & 0x07); /* dzclear(); */
          }
        }
      }

      if (k == ',')
      {
        if (bc > -1)
        {
          if (bc == 0)
          {
            printf("Fixed background color disabled\n");
          }
          bc--;
          if (bc > -1)
          {
            printf("Fixed background Color = %d\n",bc);
            dzbackground(bc); /* dzclear(); */
          }
          else
          {
            dzbackground(c & 0x07); /* dzclear(); */
          }
        }
      }

      if (k == '[')
      {
        q--;
        if (q < 2) { q = 2; }
        printf("Line Segment length = %d\n",q);
        if (bc > -1)
        {
          dzbackground(bc); /* dzclear(); */
        }
        else
        {
          dzbackground(c & 0x07); /* dzclear(); */
        }
        p = 0;        
      }

      if (k == ']')
      {
        q++;
        if (q > 12) { q = 12; }
        printf("Line Seqment length = %d\n",q);
        if (bc > -1)
        {
          dzbackground(bc); /* dzclear(); */
        }
        else
        {
          dzbackground(c & 0x07); /* dzclear(); */
        }
        p = 0;
      }
      
    }

  }
  while(l);

  dzclose();
}

displayTitle()
{
  printf("Dazzler Demo - Plots line segments\n");
  printf(" December, 2025 - Neil Breeden\n");
  printf(" RetroTechReboot@gmail.com\n\n");
  printf("Press '[' or ']' to change the line segment length\n");
  printf("      ',' or '.' to change the background color\n");
  printf("Press 'X' to exit the program\n");
  printf("      'H' for help\n\n");
  printf("If you're running the Dazzler via emulation on the S-132\n");
  printf("  Press <ctrl><alt><F5> to change to the Dazzler\n");
  printf("        <ctrl><alt><F1> to change to the CPM console\n\n");
}

