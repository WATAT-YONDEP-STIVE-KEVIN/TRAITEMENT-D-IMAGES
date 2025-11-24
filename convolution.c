#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Fonction pour appliquer un filtre médian
void filtre_median(unsigned char *pixels_entree, unsigned char *pixels_sortie, int largeur, int hauteur, int taille_noyau) {
  int demi_taille = taille_noyau / 2;

  for (int i = demi_taille; i < hauteur - demi_taille; i++) {
    for (int j = demi_taille; j < largeur - demi_taille; j++) {
      // Créer un tableau pour stocker les valeurs du voisinage
      unsigned char voisinage[taille_noyau * taille_noyau];
      int k = 0;
      for (int y = i - demi_taille; y <= i + demi_taille; y++) {
        for (int x = j - demi_taille; x <= j + demi_taille; x++) {
          voisinage[k++] = pixels_entree[y * largeur + x];
        }
      }

      // Trier le voisinage
      qsort(voisinage, taille_noyau * taille_noyau, sizeof(unsigned char),
            (int(*)(const void *, const void *)) memcmp);

      // Assigner la valeur médiane au pixel de sortie
      pixels_sortie[i * largeur + j] = voisinage[taille_noyau * taille_noyau / 2];
    }
  }
}

// Fonction pour appliquer un filtre moyenneur
void filtre_moyenneur(unsigned char *pixels_entree, unsigned char *pixels_sortie, int largeur, int hauteur, int taille_noyau) {
  int demi_taille = taille_noyau / 2;

  for (int i = demi_taille; i < hauteur - demi_taille; i++) {
    for (int j = demi_taille; j < largeur - demi_taille; j++) {
      int somme = 0;
      for (int y = i - demi_taille; y <= i + demi_taille; y++) {
        for (int x = j - demi_taille; x <= j + demi_taille; x++) {
          somme += pixels_entree[y * largeur + x];
        }
      }

      // Calculer la moyenne et l'assigner au pixel de sortie
      pixels_sortie[i * largeur + j] = somme / (taille_noyau * taille_noyau);
    }
  }
}

// Fonction pour appliquer un filtre gaussien
void filtre_gaussien(unsigned char *pixels_entree, unsigned char *pixels_sortie, int largeur, int hauteur, int taille_noyau, double sigma) {
  int demi_taille = taille_noyau / 2;

  // Créer le noyau gaussien
  double noyau[taille_noyau * taille_noyau];
  double somme_noyau = 0;
  for (int y = -demi_taille; y <= demi_taille; y++) {
    for (int x = -demi_taille; x <= demi_taille; x++) {
      noyau[y + demi_taille * (x + demi_taille)] =
          exp(-(x * x + y * y) / (2 * sigma * sigma));
      somme_noyau += noyau[y + demi_taille * (x + demi_taille)];
    }
  }

  // Normaliser le noyau
  for (int i = 0; i < taille_noyau * taille_noyau; i++) {
    noyau[i] /= somme_noyau;
  }

  for (int i = demi_taille; i < hauteur - demi_taille; i++) {
    for (int j = demi_taille; j < largeur - demi_taille; j++) {
      int somme = 0;
      int k = 0;
      for (int y = i - demi_taille; y <= i + demi_taille; y++) {
        for (int x = j - demi_taille; x <= j + demi_taille; x++) {
          somme += pixels_entree[y * largeur + x] * noyau[k++];
        }
      }

      // Assigner la valeur pondérée au pixel de sortie
      pixels_sortie[i * largeur + j] = (unsigned char) somme;
    }
  }
}

int main() {
  // Dimensions de l'image
  int largeur = 256;
  int hauteur = 256;

  // Allouer de la mémoire pour les pixels d'entrée et de sortie
  unsigned char *pixels_entree = malloc(largeur * hauteur * sizeof(unsigned char));
  if (pixels_entree == NULL) {
    perror("Erreur d'allocation de mémoire");
    exit(EXIT_FAILURE);
  }
  unsigned char *pixels_sortie = malloc(largeur * hauteur * sizeof(unsigned char));
  if (pixels_sortie == NULL) {
    perror("Erreur d'allocation de mémoire");
    exit(EXIT_FAILURE);
  }

  // Initialiser les pixels d'entrée (remplir avec des valeurs fictives)
  for (int i = 0; i < hauteur; i++) {
    for (int j = 0; j < largeur; j++) {
      pixels_entree[i * largeur + j] = rand() % 256; // Valeurs aléatoires de 0 à 255
    }
  }

  // Afficher le menu
  int choix;
  do {
    printf("Choisissez un filtre :n");
    printf("1. Filtre médiann");
    printf("2. Filtre moyenneurn");
    printf("3. Filtre gaussienn");
    printf("0. Quittern");
    printf("Entrez votre choix : ");
    scanf("%d", &choix);

    switch (choix) {
      case 1: {
        int taille_noyau;
        printf("Entrez la taille du noyau (impair) : ");
        scanf("%d", &taille_noyau);
        filtre_median(pixels_entree, pixels_sortie, largeur, hauteur, taille_noyau);
        break;
      }
      case 2: {
        int taille_noyau;
        printf("Entrez la taille du noyau (impair) : ");
        scanf("%d", &taille_noyau);
        filtre_moyenneur(pixels_entree, pixels_sortie, largeur, hauteur, taille_noyau);
        break;
      }
      case 3: {
        int taille_noyau;
        double sigma;
        printf("Entrez la taille du noyau (impair) : ");
        scanf("%d", &taille_noyau);
        printf("Entrez l'écart type (sigma) : ");
        scanf("%lf", &sigma);
        filtre_gaussien(pixels_entree, pixels_sortie, largeur, hauteur, taille_noyau, sigma);
        break;
      }
      case 0:
        break;
      default:
        printf("Choix invalide.n");
    }
  } while (choix != 0);

  // Affichage des pixels convolués
  printf("Pixels convolués :n");
  for (int i = 0; i < hauteur; i++) {
    for (int j = 0; j < largeur; j++) {
      printf("%hhu ", pixels_sortie[i * largeur + j]);
    }
    printf("n");
  }

  // Libérer la mémoire
  free(pixels_entree);
  free(pixels_sortie);

  return 0;
}
