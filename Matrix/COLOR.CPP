#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <dos.h>

  typedef struct {
    int Red;
    int Green;
    int Blue;
  } t_rgb;

#define KOLCOL 16

void GetColorReg (int,t_rgb*);
void SetColorReg (int,t_rgb);

void SaveColorReg();
void RestoreColorReg();

  t_rgb OrigColor[KOLCOL]= {0};
/*************************************************************************/
int main() {
  int i;
  t_rgb newcolor[7];

  newcolor[0].Red  = 5;
  newcolor[0].Green= 5;
  newcolor[0].Blue = 5;

  newcolor[1].Red  = 10;
  newcolor[1].Green= 10;
  newcolor[1].Blue = 10;

  newcolor[2].Red  = 20;
  newcolor[2].Green= 20;
  newcolor[2].Blue = 20;

  newcolor[3].Red  = 30;
  newcolor[3].Green= 30;
  newcolor[3].Blue = 30;

  newcolor[4].Red  = 40;
  newcolor[4].Green= 40;
  newcolor[4].Blue = 40;

  newcolor[5].Red  = 50;
  newcolor[5].Green= 50;
  newcolor[5].Blue = 50;

  newcolor[6].Red  = 63;
  newcolor[6].Green= 63;
  newcolor[6].Blue = 63;

  SaveColorReg();
  SetColorReg (1,newcolor[0]);
  SetColorReg (2,newcolor[1]);
  SetColorReg (3,newcolor[2]);
  SetColorReg (4,newcolor[3]);
  SetColorReg (5,newcolor[4]);
  SetColorReg (20,newcolor[5]);
  SetColorReg (7,newcolor[6]);
  clrscr();
  printf ("\n\n");
  for (i= 1; i <= 6; i++) {
    textcolor (i);
    cprintf ("Color # ");
    textcolor (i+1);
    cprintf ("%d\n\r",i);
  }
  getch();
  RestoreColorReg();
  return 0;
};
//-------------------------------------------------------------------------
void GetColorReg (int color, t_rgb *tabl) {
    union REGS Rg;

  Rg.x.ax= 0x1015;
  Rg.x.bx= color;
  int86 (0x10,&Rg,&Rg);
  tabl->Red  = Rg.h.dh;
  tabl->Green= Rg.h.ch;
  tabl->Blue = Rg.h.cl;
};
//-------------------------------------------------------------------------
void SetColorReg (int color, t_rgb tabl) {
    union REGS Rg;

  Rg.x.ax= 0x1010;
  Rg.x.bx= color;
  Rg.h.dh= tabl.Red;
  Rg.h.ch= tabl.Green;
  Rg.h.cl= tabl.Blue;
  int86 (0x10,&Rg,&Rg);
};
//-------------------------------------------------------------------------
void SaveColorReg() {
  for (int i= 0; i < KOLCOL; i++) {
    GetColorReg (i,&OrigColor[i]);
  }
};
//-------------------------------------------------------------------------
void RestoreColorReg() {
  for (int i= 0; i < KOLCOL; i++) {
    SetColorReg (i,OrigColor[i]);
  }
};
//-------------------------------------------------------------------------