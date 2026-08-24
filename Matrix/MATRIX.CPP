/*
                                  The Matrix

  matrix.exe [-key [-key]]
    -c=n           Использовать указанный цвет
                   Цвет в пределах {1..7}
                   По умолчанию используется цвет с номером 2 (темно-зеленый)
    -l             Подавить вывод надписи.
    -g             Использовать градиент
                   Используется 6 градаций выбраного цвета
    -d             Плавное изменение цветов ???
    -v             Версия, разработчик
    -{h|?}         Вывод справки
    -p=password    Указать строку выхода из программы
                   Строка росле набора которой происходит выход из
                   программы. По умолчанию это Esc. Строка должна
                   быть в кавычках.
    -s=n           Скорость в пределах {1..5}
*/
#include <conio.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <dos.h>
#include "matrix.h"
#include "args.h"

#define K_GRAD 6  // Количество градаций цвета
#define K_LINE 8  // Количество линий одного цвета
#define KL (K_GRAD*K_LINE)
#define HICOLOR 0x08
#define LX 80
#define LY 50

extern void ShowLogo (int,int);
extern void FillKey (t_param*, char*);
extern void SetGradient(int);
extern void RestoreColorReg();

void Init(int, char**);
void Run();
void Done();
void Version();
void Help();

void Manage();
void ClearM();
void Apdate();

void RandomStr (char[]);
int  RandomSpeed (int);

  melement Matrix[50][80]= {NULL};
//  t_line   *Lines= NULL;
  t_line   Lines[KL];
  struct text_info Tinf;

  extern t_param Params;

//#define DEBUG

#ifdef DEBUG
void Debug();
  FILE *Fn;
#define FILENAME "debug.txt"
#endif DEBUG
//---------------------------- The Matrix ---------------------------------
int main(int argc, char *argv[]) {

  Init (argc,argv);
  if (Params.Help) { Help(); exit (0); }
  if (Params.Version) { Version(); exit (0); }
  Run();
  Done();
  return 0;
};
//-------------------------------------------------------------------------
void Init(int ac, char *av[]) {
    int i;

  FillKey (&Params,BY_DEFAULT);
  for (i= 1; i < ac; i++) {
    FillKey (&Params,av[i]);
  }
  if ((Params.Help) || (Params.Version)) {
    return;
  }
//  Lines= new t_line[KL];
//  Lines= (t_line*)calloc (KL,sizeof(t_line));
//  printf ("%d\n",sizeof(Lines));
  for (i= 0; i < KL; i++) {
    Lines[i].isWork= false;
    Lines[i].speed= 0;
    Lines[i].X= Lines[i].Y= 0;
    Lines[i].color= 0;
    Lines[i].hcolor= 0;
    Lines[i].len= 0;
  }
  gettextinfo (&Tinf);
#ifdef DEBUG
  if ((Fn= fopen(FILENAME,"w")) == NULL) {
    perror ("DEBUG:");
    exit (1);
  }
#endif DEBUG
};
//-------------------------------------------------------------------------
void Run() {
  bool isExit= false;
  char ch, ptr= 0;

  clrscr();
  textmode (C4350);
  _setcursortype (_NOCURSOR);
  if (Params.Gradient) {
    SetGradient (Params.Color);
  }
  if (!Params.noLogo) {
    ShowLogo (Params.Gradient ? 5 : Params.Color,100);
  }
  gettext (1,1,LX,LY,Matrix);

  while (!isExit) {
    Manage();
    ClearM();
    Apdate();
//    getch();
#ifdef DEBUG
    Debug();
#endif DEBUG
    if (kbhit()) {
      ch= getch();
      if (Params.Password == NULL) {
        if (ch == 27) {
          isExit= true;
        }
      } else {
        if (Params.Password[ptr] == ch) {
          ptr++;
        } else {
          ptr= 0;
        }
        if (ptr == strlen(Params.Password)) { isExit= true; }
      }
    }
    delay (Params.Speed*50);
  }
};
//-------------------------------------------------------------------------
void Done() {
  clrscr();
  textmode (Tinf.currmode);
  if (Params.Gradient) {
    RestoreColorReg();
  };
  _setcursortype (_NORMALCURSOR);
//  delete[] Lines;
//  delete[] Matrix;
#ifdef DEBUG
  fclose (Fn);
#endif DEBUG
};
//-------------------------------------------------------------------------
void Version() {
  printf ("matrix.exe v. 2.0-5 Copyright (C) by Andrey(NPro), 2004\n"
          "the matrix comes with ABSOLUTELY NO WARRANTY!\n");
};
//-------------------------------------------------------------------------
void Help() {
printf ("\nTHE MATRIX - Программа имитируящая падение символов позаимствованное из\n"
        "\tондоименного фильма. Все возможности программы реализованы\n"
        "\tв текстовом режиме.\n\n");
printf ("ИСПОЛЬЗОВАНИЕ:\n");
printf ("  matrix.exe [-key [-key]]\n"
        "  где -key может принимать следующие значения:\n"
        "\t-c=n\tИспользовать указанный цвет в пределах {1..7}\n"
        "\t\tПо умолчанию используется цвет с номером 2 (темно-зеленый)\n"
        "\t-l\tПодавить вывод логотипа\n"
        "\t-g\tИспользовать градиент\n"
        "\t-p=password\tСтрока росле набора которой происходит выход из\n"
        "\t\tпрограммы. По умолчанию это Esc.\n"
        "\t-s=n\tСкорость в пределах {1..5}\n"
        "\t-v\tВерсия, разработчик\n"
        "\t-{h|?}\tВывод справки\n");
};
//-------------------------------------------------------------------------
void Manage() {
  bool flag;
  int i,j;

  for (i= 0; i < KL; i++) {
    if (!Lines[i].isWork) {
      if (Params.Gradient) {
        Lines[i].color= (rand() % K_GRAD)+ 1;
        Lines[i].hcolor= Lines[i].color+ 1;
      } else {
        Lines[i].color= Params.Color;
        Lines[i].hcolor= Params.Color | HICOLOR;
      }
      Lines[i].len= (rand() % LY)+ 3;
      Lines[i].Y= 1;
      Lines[i].X= (rand() % 80)+ 1;
      RandomStr (Lines[i].Str);
      Lines[i].speed= RandomSpeed (Lines[i].color);
      Lines[i].isWork= true;
    };
  }
};
//-------------------------------------------------------------------------
void ClearM() {
  for (int i= 0; i < LY; i++) {
    for (int j= 0; j < LX; j++) {
      if (Matrix[i][j].Symb <= (char)126) {
        Matrix[i][j].Symb= Matrix[i][j].Color= 0x00;
  } } }
};
//-------------------------------------------------------------------------
void Apdate() {
    int i,j,k;
    int bY, eY;

  for (i= 1; i <= K_GRAD; i++) {
    for (j= 0; j < KL; j++) {
//      if ((Lines[j].color == i) && (Lines[j].isWork)) {
      if (Lines[j].color == i) {
        if ((Lines[j].Y - Lines[j].len) > LY) {
          Lines[j].isWork= false;
        } else {
          bY= (Lines[j].Y > LY) ? LY : Lines[j].Y;
          eY= (Lines[j].Y - Lines[j].len) < 1 ? 0 : (Lines[j].Y - Lines[j].len);
          for (k= eY; k < bY; k++) {
            Matrix[k][Lines[j].X].Symb= Lines[j].Str[k];
            Matrix[k][Lines[j].X].Color= Lines[j].color;
          }
          if (bY < LY) { Matrix[bY-1][Lines[j].X].Color= Lines[j].hcolor; };
          Lines[j].Y+= Lines[j].speed;
        }
      }
    }
  };
  puttext (1, 1, LX, LY, Matrix);
};
//-------------------------------------------------------------------------
void RandomStr (char S[]) {
  for (int i= 0; i < LY; i++) {
    S[i]= (char)(rand() % 94)+ 33;
  }
};
//-------------------------------------------------------------------------
    char Speed[6][10]= {{1,1,1,2,2,2,3,3,4,5},{1,1,1,2,2,3,3,4,4,5},
                        {1,1,2,2,3,3,4,4,5,5},{1,1,2,2,3,3,4,4,5,5},
                        {1,2,2,3,3,4,4,5,5,5},{1,2,3,3,4,4,4,5,5,5}};
int RandomSpeed (int cl) {
  int n= (rand() % 10);
  return Speed[cl-1][n];
};
//-------------------------------------------------------------------------
#ifdef DEBUG
void Debug() {
    static int iter= 1;
    int i;

  fprintf (Fn,"Итерация № %d\n",iter);
  for (i= 0; i < 2; i++) {
    fprintf (Fn,"%02d isWork= %d\n",i,Lines[i].isWork);
    fprintf (Fn,"%02d speed = %d\n",i,Lines[i].speed);
    fprintf (Fn,"%02d X= %02d, Y=%02d\n",i,Lines[i].X,Lines[i].Y);
    fprintf (Fn,"%02d color = %d\n",i,Lines[i].color);
    fprintf (Fn,"%02d hcolor= %d\n",i,Lines[i].hcolor);
    fprintf (Fn,"%02d len   = %d\n",i,Lines[i].len);
    fprintf (Fn,"%02d Str   = ",i);
    for (int j= 0; j < LY; j++) {
      fprintf (Fn,"%d,",Lines[i].Str[j]);
    }
    fprintf (Fn,"\n-------------------------------------\n");
  };
  fprintf (Fn,"\n\n");
  iter++;
};
#endif DEBUG
//-------------------------------------------------------------------------
/*
                    ┌───             ┌───────┌─
                       ┌────    ┌───  ┌─      ┌──────
                       ┌─  ┌     ┌─   ┌─      ┌─    ┌
                       ┌─        ┌─ ┌───      ┌─  ┌
                       ┌─        ┌─── ┌─      ┌────
                       ┌─        ┌─   ┌─      ┌─  ┌
                      ┌──        ┌─  ┌───    ┌──    ┌
                        ┌───────┌───           ┌─────


   ┌─
     ┌                              ┌────                ┌─────┌───   ┌──
    ┌─        ┌        ┌       ┌─────   ┌    ┌───      ┌───      ┌─    ┌
     ┌─      ┌────────┌──      ┌   ┌─        ┌   ┌      ┌─        ┌─  ┌
     ┌┌─    ┌ ┌      ┌  ┌─         ┌─        ┌   ┌      ┌─         ┌─┌
     ┌ ┌─  ┌  ┌     ┌    ┌─        ┌─        ┌───       ┌─        ┌──
     ┌  ┌─┌   ┌    ┌────────       ┌─────────┌ ┌─       ┌─         ┌──
     ┌   ┌    ┌   ┌        ┌─      ┌─        ┌  ┌─      ┌─        ┌  ┌─
     ┌       ┌─  ┌──      ┌────────┌──       ┌─  ┌─     ┌─       ┌    ┌─
    ┌─                            ┌─              ┌────┌───    ┌──   ┌───

*//*

 ┌──           
   ┌─                                       ┌───────                    ┌────┌────   ┌───
 ┌─────         ┌──         ┌─       ┌────────    ┌─   ┌─────        ┌─────    ┌──    ┌─
   ┌────       ┌──────────┌────      ┌─    ┌──         ┌─    ┌─       ┌──       ┌──  ┌─
   ┌─ ┌──     ┌─ ┌─      ┌─  ┌──           ┌──         ┌─    ┌─       ┌──        ┌──┌─
   ┌─  ┌──   ┌─  ┌─     ┌─    ┌──          ┌──         ┌──────        ┌──      ┌───
   ┌─   ┌── ┌─   ┌─    ┌──────────         ┌───────────┌─ ┌──         ┌──        ┌───
   ┌─    ┌───    ┌─   ┌─        ┌──        ┌──         ┌─   ┌──       ┌──       ┌─ ┌──
   ┌─     ┌─   ┌───  ┌───      ┌───────────┌────       ┌──    ┌──     ┌──      ┌─    ┌──
 ┌───                                    ┌───                   ┌────┌────   ┌───   ┌─────

*/






