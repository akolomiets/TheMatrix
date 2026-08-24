/* -Ok- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "matrix.h"
#include "args.h"

    char *Errors[]= {/*0*/"Не полное определение параметра",
                     /*1*/"Значение параметра не корректно",
                     /*2*/"Указанный параметр не поддерживается"};
    t_param Params;
//-------------------------------------------------------------------------
void ErrMsg (int NErr, char pr[]) {
  fprintf (stderr,"Ошибка: %s (%s)\n",Errors[NErr],pr);
  exit (1);
};
//-------------------------------------------------------------------------
void FillKey (t_param *Pr, char *ParamStr) {
    char *tmp= NULL;
    int N, i, j;

  if (ParamStr == BY_DEFAULT) {
    Pr->Color   = 2;
    Pr->noLogo  = false;
    Pr->Gradient= false;
    Pr->Version = false;
    Pr->Help    = false;
    Pr->Password= NULL;
    Pr->Speed   = 1;
  } else {
    if (ParamStr[0] == '-') {
      i= 1;
      while (i < strlen(ParamStr)) {
        switch (ParamStr[i]) {
        case 'c':
        case 's': tmp= strchr (ParamStr,'=');
                  if (tmp == NULL) {
                    ErrMsg (0,ParamStr);
                  } else {
                    if ((N= atoi (++tmp)) == 0)
                      ErrMsg (1,ParamStr);
                     *(--tmp)= '\0';
                    if (ParamStr[1] == 'c')
                      Pr->Color= ((N > 7) || (N < 1)) ? 2 : N;
                    else
		      Pr->Speed= ((N > 5) || (N < 1)) ? 2 : N;
		  } break;

        case 'h':
        case '?': Pr->Help= true; break;

        case 'l': Pr->noLogo= true; break;

        case 'g': Pr->Gradient= true; break;

        case 'p': tmp= strchr (ParamStr,'=');
                  if (tmp == NULL) {
                    ErrMsg (0,ParamStr);
		  } else {
                    tmp[strlen(tmp)]= '\0';
                    Pr->Password= new char[strlen(tmp)];
                    strcpy (Pr->Password,tmp+1);
                    *tmp= '\0';
		  };
	          break;

        case 'v': Pr->Version= true; break;
        default : ErrMsg (2,ParamStr);
        }
        i++;
      }
    } else { ErrMsg (1,ParamStr); }
  }
}
//-------------------------------------------------------------------------