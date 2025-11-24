#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "grayTraitment.h"

#define extern LARGEUR 1025
#define extern HAUTEUR 1025
#define  MAX_PIXEL_PAR_LIGNE 25

int tableau_image[HAUTEUR][LARGEUR];
int tableau_image_copie[HAUTEUR][LARGEUR];


//------------------------------------------------------Lire le fichier--------------------------//

FILE * lire_information_fichier(int * hauteur, int * largeur, int * max_pixel, char * nom_fichier_image_a_lire) {

    FILE * fichier = NULL; //Déclarer statique pourconserver l'etat du fichier et garder sa valeur meme si la fonction est apélé plusieurs fois
    char format_entete_fichier_pgm[3] = {'\0'}; //initiallise les elements du tableau avec la valeur NULL('0')
    char donnee_aleatoire[80] = {'\0'};
    memset((void* )donnee_aleatoire, '\0', 80); //initialise tous les octects du tableau a 0

    fichier = fopen(nom_fichier_image_a_lire, "r");

    if (!fichier) {
        printf("Erreur : impossible d'ouvrir le fichier");
        exit(EXIT_FAILURE);
    }
    else {
        fscanf(fichier, "%2c",  format_entete_fichier_pgm); //on stocke l'entete du fichier pgm dans format_entete_fichier_pagm
        printf("format = %s\n", format_entete_fichier_pgm);

        if (strcmp(format_entete_fichier_pgm, "P2") != 0) {
            fgets(donnee_aleatoire, 70, fichier);
            fscanf(fichier, "%d", largeur); //Lis la largeur de l'image et stocke dan largeur_image
            fscanf(fichier, "%d", hauteur);
            fscanf(fichier, "%d", max_pixel);
        }

    }
    
    return fichier;
}

int minimum(int a,int b){
    return a > b ? b: a;
}
//------------------------------ecrire l'image contenudans un fichier pgm dans un tableau -------------------------//

void ecrire_fichier_pgm_dans_tableau_image_pixel(int tableau_image[HAUTEUR][LARGEUR], int * hauteur, int * largeur, int * max_pixel, char * nom_fichier) {

    int ligne = 0, colonne = 0;
    FILE * fichier = lire_information_fichier(hauteur, largeur, max_pixel, nom_fichier);

    if (!fichier) {
        printf("Erreur : impossible d'ouvrir le fichier");
        exit(EXIT_FAILURE);
    }
    else {
        printf("lecture : hauteur = %d \t largeur = %d\n", *hauteur, *largeur);
        for (ligne = 0; ligne < minimum(HAUTEUR - 1, *hauteur); ligne++) {
            for (colonne = 0; colonne <  minimum( LARGEUR - 1, *largeur); colonne++) {
                fscanf(fichier, "%d", &tableau_image[ligne][colonne]);
            }
        }
        fclose(fichier);
    }
}

//------------------------------ecrire l'image contenu dans un tableau dans un fichier pgm--------------------------//

void ecrire_tableau_image_pixel_dans_fichier_pgm(char * nom_fichier_de_sortie, int image_tableau[HAUTEUR][LARGEUR], char * commentaire, int * hauteur, int * largeur, int * max_pixel) {

    int ligne = 0, colonne = 0;
    FILE * fichier = fopen(nom_fichier_de_sortie, "w");

    if (!fichier) {
        printf("Erreur : impossible d'ouvrir le fichier");
        exit(EXIT_FAILURE); 
    }
    else {

        fprintf(fichier, "P2\n");
        fprintf(fichier, "%s\n", commentaire);
        fprintf(fichier, "%d %d\n", *hauteur, *largeur);
        fprintf(fichier, "%d\n", *max_pixel);

        for ( ligne = 0; ligne < *hauteur; ligne++) {
            for (colonne = 0; colonne < *largeur; colonne++) {
                fprintf(fichier, "%d", tableau_image[ligne][colonne]);

                if (MAX_PIXEL_PAR_LIGNE > 1) {
                    fprintf(fichier, " ");
                }
                if ((colonne % MAX_PIXEL_PAR_LIGNE) == 0) {
                    fprintf(fichier, "\n");
                }
        }
        if (colonne % MAX_PIXEL_PAR_LIGNE) {
            fprintf(fichier, "\n");
        }
    }
    fclose(fichier);
    }
}

//------------------------------ecrire la fonction qui fait la convolution--------------------------//

#

void filtre_median(int tableau_image[HAUTEUR][LARGEUR], int tableau_image_sortie[HAUTEUR][LARGEUR], int largeur, int hauteur, int taille_noyau) {
    int demi_taille = taille_noyau / 2;
    int valeur_largeur = largeur;
    int taille = taille_noyau * taille_noyau;

    for (int i = demi_taille; i < hauteur - demi_taille; i++) {
        for (int j = demi_taille; j < largeur - demi_taille; j++) {
            // Créer un tableau pour stocker les valeurs du voisinage
            int voisinage[taille];
            int k = 0;
            for (int y = i - demi_taille; y <= i + demi_taille; y++) {
                for (int x = j - demi_taille; x <= j + demi_taille; x++) {
                    voisinage[k] = tableau_image[y][x];
                    k++;
                }
            }
        }
    }
}
