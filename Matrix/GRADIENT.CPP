/* -Ok- */
#include <dos.h>

#define KOLCOLOR 16
#define KOL_GRAD 7

#define BLUE_MASK  0x01
#define GREEN_MASK 0x02
#define RED_MASK   0x04

  typedef struct {
    int Red;
    int Green;
    int Blue;
  } t_rgb;

  const char AddrTab[KOL_GRAD]= {1, 2, 3, 4, 5,20, 7};
  const char GradVal[KOL_GRAD]= {5,10,20,30,40,50,63};

  t_rgb OrigColor[KOLCOLOR]= {0};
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
  for (int i= 0; i < KOLCOLOR; i++) {
    GetColorReg (i,&OrigColor[i]);
  }
};
//-------------------------------------------------------------------------
void RestoreColorReg() {
  for (int i= 0; i < KOLCOLOR; i++) {
    SetColorReg (i,OrigColor[i]);
  }
};
//-------------------------------------------------------------------------
void SetGradient(int color) {
    t_rgb tmp= {0,0,0};

  SaveColorReg();
  for (int i= 0; i < KOL_GRAD; i++) {
    if (color & BLUE_MASK) { tmp.Blue= GradVal[i]; }
    if (color & GREEN_MASK) { tmp.Green= GradVal[i]; }
    if (color & RED_MASK) { tmp.Red= GradVal[i]; }
    SetColorReg (AddrTab[i],tmp);
  }
};
//-------------------------------------------------------------------------