#ifndef __ARGS_H
#define __ARGS_H

#include <stdlib.h>
#include "matrix.h"

#define BY_DEFAULT NULL

typedef struct prm {
  byte Color;        // Цвет символов
  bool noLogo;       // Показывать логотип ?
  bool Gradient;     // Использовать градиент
  bool Version;      // Вывести версию и разработчика
  bool Help;         // Короткая справка
  char *Password;    // Код выхода
  int Speed;         // Скорость
} t_param;

#endif  __ARGS_H