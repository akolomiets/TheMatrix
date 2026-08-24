#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int, char *argv[]) {
    FILE *Fd;
    char Str[80];
    int N, ptr;

  if ((Fd= fopen(argv[1],"r")) == NULL) {
    perror (argv[1]);
    exit (1);
  };
  printf ("\n\n");
  while (fgets(Str,80,Fd)) {
    if (Str[strlen(Str)-1] == '\n') { Str[strlen(Str)-1]= '\0'; }
    while ((strlen(Str) % 8) != 0) { strcat (Str," "); }
    ptr= 0;
    for (int i= 1; i <= (strlen(Str) / 4); i++) {
      N= 0x00;
      for (int j= 0; j < 4; j++) {
        N<<= 2;
        switch (Str[ptr+j]) {
          case ' ': break;
          case 'Ú': N|= 0x01; break;
          case 'Ä': N|= 0x02; break;
        }
      };
      printf ("0x%02X,",N);
      ptr+= 4;
    }
    printf ("\n");
  };
  fclose (Fd);
  return 0;
}