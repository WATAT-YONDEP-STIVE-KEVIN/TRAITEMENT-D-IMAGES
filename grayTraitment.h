#ifndef INCLUDE_GRAYTRAITMENT_H
#define INCLUDE_GRAYTRAITMENT_H

#define LARGEUR 1025
#define HAUTEUR 1025

FILE * lire_information_fichier(int * hauteur, int * largeur, int * max_pixel, char * nom_fichier_image_a_lire);
void ecrire_fichier_pgm_dans_tableau_image_pixel(int tableau_image[HAUTEUR][LARGEUR], int * hauteur, int * largeur, int * max_pixel, char * nom_fichier);
void ecrire_tableau_image_pixel_dans_fichier_pgm(char * nom_fichier_de_sortie, int image_tableau[HAUTEUR][LARGEUR], char * commentaire, int * hauteur, int * largeur, int * max_pixel) ;
void filtre_median(int tableau_image[HAUTEUR][LARGEUR],int tableau_image_sortie[HAUTEUR][LARGEUR], int largeur, int hauteur, int taille_noyau);
int minimum(int a,int b);

#endif