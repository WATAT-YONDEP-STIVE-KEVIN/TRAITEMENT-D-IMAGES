#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct PGM {
  char type[3];
  unsigned char **data;
  unsigned int width;
  unsigned int height;
  unsigned int grayvalue;
} PGM;

// ... other functions remain the same ...

PGM *filter(PGM *pgm, int filt_size) {
  PGM *pgm1 = malloc(sizeof(PGM));
  int s = filt_size / 2;
  int sq = filt_size * filt_size;
  int *a = (int *)malloc(sq * sizeof(int)); // Allocate memory for a once

  strcpy(pgm1->type, pgm->type);
  pgm1->height = pgm->height;
  pgm1->width = pgm->width;
  pgm1->grayvalue = pgm->grayvalue;
  pgm1->data = malloc(pgm->height * sizeof(unsigned char *));
  for (int i = 0; i < pgm->height; i++) {
    pgm1->data[i] = malloc(pgm->width * sizeof(unsigned char));
  }

  // ... loop to process pixels ...

  qsort(a, m + 1, sizeof(int), cmp);

  for (int i = 0; i < pgm->height; i++) {
    for (int j = 0; j < pgm->width; j++) {
      pgm1->data[i][j] = (char)p;
    }
  }

  free(a); // Free memory for a after loop finishes
  return pgm1;
}

int main()
{
  PGM *pgm = malloc(sizeof(PGM));
  printf("Enter the PGM file name with extension\n");
  char ch[30];
  scanf("%s", ch);
  if (openPGM(pgm, ch))
  {
    printImageDetails(pgm, ch);
    int choice;
    printf("Enter the size of the filter window\n");
    scanf("%d", &choice);
    if (choice && 1)
    {
      PGM *filtered = filter(pgm, choice);
      saveImage(filtered, "filtered.pgm");
      printf("The image file has been filtered\n");
      free(filtered->data);
      free(filtered);
    }
    else
    {
      printf("Wrong size for the filter window\n");
      exit(EXIT_FAILURE);
    }
  }
  free(pgm->data);
  free(pgm);
  return 0;
}

