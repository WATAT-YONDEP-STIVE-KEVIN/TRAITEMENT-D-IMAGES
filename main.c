#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "grayTraitment.h"

int tableauImage[HAUTEUR][LARGEUR];
int tableauImageCopie[HAUTEUR][LARGEUR];
int main() {

    int hauteur  = 0 ;
    int largeur = 0 ;
    int max_pixel = 0 ;

    char * nom_fichier_pgm = "Dog_BeforeFilter.pgm" ;
    char * nom_sortie_fichier_pgm = "Dog_BeforeFilter2.pgm";

    ecrire_fichier_pgm_dans_tableau_image_pixel(tableauImage, &hauteur, &largeur, &max_pixel, nom_fichier_pgm);
//Copie dans le deuxieme tableau
    for (int i = 0; i < HAUTEUR; i++) {
        for (int j = 0; j < LARGEUR; j++) {
            tableauImageCopie[i][j] = tableauImage[i][j];
        }
    }


    return 0;
}