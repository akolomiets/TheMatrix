#ifndef __MATRIX_H
#define __MATRIX_H

typedef enum{false,true} bool;
typedef unsigned char    byte;
typedef unsigned int     uint;

typedef struct {
  byte Symb;
  byte Color;
} melement;

typedef struct {
  bool isWork;   // Отображается ли эта запись?
  int speed;     // Скорось прохождения
  int X,Y;       // Координаты головы
  byte color;    // Цвет линии
  byte hcolor;   // Цвет головы
  byte len;      // Длина хвоста
  char Str[50];  // Отображаемая строка
} t_line;

#endif  __MATRIX_H
