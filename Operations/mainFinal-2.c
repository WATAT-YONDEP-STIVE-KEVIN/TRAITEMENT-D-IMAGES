// Tout les traitements suivants se feront avec les images au format PGM dont la structure du fichier est la suivante:
// P2 signifie image en niveau de gris
// # Ligne de commentaire
// Taille_longueur Taille_hauteur
// valeur maximum d'un pixel
// donnée des pixel...
//
// Exemple
// P2 
// # bonjour
// 4 8
// 4
// 0 2 0 0 4 0 2 0 3 0 0 0 1 0 
// 4 0 2 0 2 1 0 0 3 3 3 1 1 1
// 6 lignes de plus des données de pixel

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include <limits.h>
#include <time.h>
#include <complex.h>
#include <fftw3.h>

#define MAX_HEIGHT 1025
#define MAX_WIDTH 1025
#define MAX_PIXELS_PER_LINE 25
#define MAX_ITERATIONS 100

#define MIN( x, y ) ( ( x ) < ( y ) ? ( x ) : ( y ) )

int theImageArray[1025][MAX_WIDTH];
int theImageArrayDup[1025][MAX_WIDTH];



//**************************************************************
//**************************************************************
//******************Strucure et lecture de l'image**************

FILE* read_pgm_file_info(int* height, int* width, int* maxPixel, char* pgmFname){
    static FILE* fp = 0L ;
    char pgmFormatFlag[3] =  { '\0' } ;

    char trash[80] = { '\0' } ;
    memset ( ( void * ) trash, '\0', 80 ) ;

    fp = fopen ( pgmFname, "r" ) ;

    if ( fp ){
        // verification de la signature de l'image
        fscanf ( fp, "%2c\n", pgmFormatFlag ) ;
        printf ( "%s\n", pgmFormatFlag ) ;
        if ( ! strcmp ( pgmFormatFlag, "P2" ) ){
            fgets (  trash, 70, fp ) ;
            fscanf ( fp, "%i", width ) ;
            fscanf ( fp, "%i", height ) ;
            fscanf ( fp, "%i", maxPixel ) ;
        }
        //fclose ( fp ) ;
    }

    return fp ;
}

void write_pgm_file_from_array(char* pgmOutFileName, int imageArray[][MAX_WIDTH], char* commentLine, int height, int width, int maxPixel){
    int row = 0 ;
    int col = 0 ;
    FILE* fp = fopen ( pgmOutFileName, "w" ) ;
    if ( fp ){
        // Informations sur l'image
        fprintf ( fp, "P2\n" ) ;
        fprintf ( fp, "%s\n", commentLine ) ;
        fprintf ( fp, "%u %u\n", width, height ) ;
        fprintf ( fp, "%u\n", maxPixel ) ;
        
        for ( row = 0 ; row < height ; row ++ )
        {
            for ( col = 0 ; col < width ; col ++ ) {
                fprintf ( fp, "%u", imageArray[row][col] ) ;
                if ( MAX_PIXELS_PER_LINE > 1 )
                {
                    fprintf ( fp, " " ) ;
                }
                if ( ( col % MAX_PIXELS_PER_LINE ) == 0 )
                {
                    fprintf ( fp, "\n" ) ;
                }
            }
            // Watch out of special case of width == 70
            if ( col % MAX_PIXELS_PER_LINE ){
                fprintf ( fp, "\n" ) ;
            }
        }
        fclose ( fp ) ;
    }
    return ;
}

void read_pgm_file_into_array(int imageArray[][MAX_WIDTH], int* height, int* width, int* maxPixel,  char* pgmInFileName){
    int row = 0 ;
    int col = 0 ;
    FILE* fp = read_pgm_file_info ( height, width, maxPixel, pgmInFileName ) ;
    char trash = ' ';
    char yesThreshold = ' ';

    if ( fp ){
        printf ( "lecture height=%d, width=%d\n", *height, *width ) ;
        for ( row = 0 ; row < MIN( MAX_HEIGHT - 1, *height ) ; row ++ )
        {
            for ( col = 0 ; col < MIN( MAX_WIDTH -1, *width ) ; col ++ )
            {
                fscanf ( fp, "%i", &imageArray[row][col]) ;
            }
        }
        fclose ( fp ) ;
    }
    return ;
}


//******************************************************************************
//*********************Fonction pour le traitement de base**********************
//*******************************1.Traitement de base*********************************
//*******************************1.1 Luminosité*************************************

void luminosity(int theImageArray[1025][1025], int theImageArrayDup[MAX_HEIGHT][MAX_WIDTH], int height, int width) {
    float perc;
    int status;
    char* outputFileName = "luminance.pgm";

    do {
    printf("\nEntrer le pourcentage (sans le %%) entre -100(sombre) et 100(claire) de comment voulez que la luminosité change. \n");
    printf("Pourcentage :  ");
    status = scanf("%f", &perc);

    // Vérifier si la saisie est valide (un réel a été entré)
    if (status != 1) {
      printf("\nSaisie invalide. Veuillez entrer un nombre.\n");
      // Vider le buffer d'entrée pour éviter les problèmes de boucle infinie
      while (getchar() != '\n'); 
    }
    } while (status != 1);

    //Traitement proprement dit
    perc = 0.01* perc;

    if(perc >= 0){
        perc = 1.0 + perc;

        for (int i = 0; i < MAX_HEIGHT; i++) {
            for (int j = 0; j < MAX_WIDTH; j++) {
                if(perc*theImageArray[i][j]<= 255){
                    theImageArray[i][j] = perc*theImageArray[i][j];
                }
                else{
                    theImageArray[i][j] = 255;
                }
            }
        }
    }
    if(perc < 0){
        perc = 1.0 - (-perc);

        for (int i = 0; i < MAX_HEIGHT; i++) {
            for (int j = 0; j < MAX_WIDTH; j++) {
                theImageArray[i][j] = perc*theImageArray[i][j];
            }
        }
    }

    write_pgm_file_from_array ( outputFileName, theImageArray, "# test file", height, width, 255 ) ;

    printf("Traitement effectué avec succès ! L'image avec luminace a été sauvegardée sous %s\n", outputFileName);
    
}



//*******************************1.2 contraste*************************************

void native_contrast(int image[MAX_HEIGHT][MAX_WIDTH], int output[MAX_HEIGHT][MAX_WIDTH], int height, int width, float factor) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int newValue = image[y][x] * factor;
            output[y][x] = (newValue > 255) ? 255 : ((newValue < 0) ? 0 : newValue);
        }
    }
}

void linear_contrast(int image[MAX_HEIGHT][MAX_WIDTH], int output[MAX_HEIGHT][MAX_WIDTH], int height, int width, float alpha, int beta) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int newValue = alpha * image[y][x] + beta;
            output[y][x] = (newValue > 255) ? 255 : ((newValue < 0) ? 0 : newValue);
        }
    }
}

void linear_contrast_with_saturation(int image[MAX_HEIGHT][MAX_WIDTH], int output[MAX_HEIGHT][MAX_WIDTH], int height, int width, float alpha, int beta) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int newValue = alpha * image[y][x] + beta;
            output[y][x] = (newValue > 255) ? 255 : ((newValue < 0) ? 0 : newValue);
        }
    }
}

void nonlinear_contrast(int image[MAX_HEIGHT][MAX_WIDTH], int output[MAX_HEIGHT][MAX_WIDTH], int height, int width) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            output[y][x] = (int)(255 * pow((image[y][x] / 255.0), 2));
        }
    }
}

void histogram_equalization(int image[MAX_HEIGHT][MAX_WIDTH], int output[MAX_HEIGHT][MAX_WIDTH], int height, int width) {
    int histogram[256] = {0};
    int cumulative_histogram[256] = {0};
    float cdf_min = 0, cdf = 0;

    // Calcul de l'histogram
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            histogram[image[y][x]]++;
        }
    }

    for (int i = 0; i < 256; i++) {
        cdf += histogram[i];
        cumulative_histogram[i] = cdf;
        if (cdf_min == 0 && cdf != 0) {
            cdf_min = cdf;
        }
    }

    // Egalisation
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            output[y][x] = (int)(((cumulative_histogram[image[y][x]] - cdf_min) / (height * width - cdf_min)) * 255);
        }
    }
}

void adjust_contrast(int input[MAX_HEIGHT][MAX_WIDTH], int output[MAX_HEIGHT][MAX_WIDTH], int height, int width, int method, float alpha, int beta) {
    switch (method) {
        case 1:
            native_contrast(input, output, height, width, alpha);
            break;
        case 2:
            linear_contrast(input, output, height, width, alpha, beta);
            break;
        case 3:
            linear_contrast_with_saturation(input, output, height, width, alpha, beta);
            break;
        case 4:
            nonlinear_contrast(input, output, height, width);
            break;
        case 5:
            histogram_equalization(input, output, height, width);
            break;
        default:
            printf("Méthode non reconnue.\n");
            return;
    }
}

void contrastProcessing(int theImageArray[MAX_HEIGHT][MAX_WIDTH], int theImageArrayDup[MAX_HEIGHT][MAX_WIDTH], int height, int width) {
    int method;
    float alpha;
    int beta;
    char *outputFileName;

    printf("\n\n*** BIENVENUE DANS VOTRE ESPACE DÉDIÉ AU CONTRASTE D'IMAGE ****\n");
    printf("Quelle méthode de contraste voulez-vous utiliser ?\n\n");
    printf("1. Contraste natif\n");
    printf("2. Transformation linéaire\n");
    printf("3. Transformation linéaire avec saturation\n");
    printf("4. Transformation non linéaire\n");
    printf("5. Égalisation de l'histogramme\n");
    printf("\nEntrez le numéro de la méthode que vous voulez appliquer : ");
    scanf("%d", &method);
    if (method == 1) {
        printf("Entrez le facteur de contraste (ex: 1.2 pour augmenter, 0.8 pour diminuer) : ");
        scanf("%f", &alpha);
        beta = 0;
    } else if (method == 2 || method == 3) {
        printf("Entrez le facteur de contraste alpha (ex: 1.2) : ");
        scanf("%f", &alpha);
        printf("Entrez la valeur de décalage beta (ex: 20) : ");
        scanf("%d", &beta);
    }

    switch (method) {
        case 1:
            outputFileName = "image_native_contraste.pgm";
            break;
        case 2:
            outputFileName = "image_transformation_linéaire.pgm";
            break;
        case 3:
            outputFileName = "image_transformation_linéaire_saturation.pgm";
            break;
        case 4:
            outputFileName = "image_nonlineare.pgm";
            break;
        case 5:
            outputFileName = "image_egalisation_histogramme.pgm";
            break;
        default:
            printf("Méthode non reconnue.\n");
            return;
    }

    adjust_contrast(theImageArray, theImageArrayDup, height, width, method, alpha, beta);

    write_pgm_file_from_array(outputFileName, theImageArrayDup, "# Image avec contraste ajusté", height, width, 255);

    printf("Traitement effectué avec succès ! L'image ajustée a été sauvegardée sous %s\n", outputFileName);
}




//*********************6.contours*************************
// Nouvelles fonctions pour la détection de contours

void roberts_edge_detection(int input[MAX_HEIGHT][MAX_WIDTH], int output[MAX_HEIGHT][MAX_WIDTH], int height, int width) {
    int gx, gy;
    for (int y = 0; y < height - 1; y++) {
        for (int x = 0; x < width - 1; x++) {
            gx = abs(input[y][x] - input[y+1][x+1]);
            gy = abs(input[y+1][x] - input[y][x+1]);
            output[y][x] = (int)sqrt(gx*gx + gy*gy);
        }
    }
}

void sobel_edge_detection(int input[MAX_HEIGHT][MAX_WIDTH], int output[MAX_HEIGHT][MAX_WIDTH], int height, int width) {
    int gx, gy;
    int sobelX[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    int sobelY[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

    for (int y = 1; y < height - 1; y++) {
        for (int x = 1; x < width - 1; x++) {
            gx = gy = 0;
            for (int ky = -1; ky <= 1; ky++) {
                for (int kx = -1; kx <= 1; kx++) {
                    gx += input[y+ky][x+kx] * sobelX[ky+1][kx+1];
                    gy += input[y+ky][x+kx] * sobelY[ky+1][kx+1];
                }
            }
            output[y][x] = (int)sqrt(gx*gx + gy*gy);
        }
    }
}

void prewitt_edge_detection(int input[MAX_HEIGHT][MAX_WIDTH], int output[MAX_HEIGHT][MAX_WIDTH], int height, int width) {
    int gx, gy;
    int prewittX[3][3] = {{-1, 0, 1}, {-1, 0, 1}, {-1, 0, 1}};
    int prewittY[3][3] = {{-1, -1, -1}, {0, 0, 0}, {1, 1, 1}};

    for (int y = 1; y < height - 1; y++) {
        for (int x = 1; x < width - 1; x++) {
            gx = gy = 0;
            for (int ky = -1; ky <= 1; ky++) {
                for (int kx = -1; kx <= 1; kx++) {
                    gx += input[y+ky][x+kx] * prewittX[ky+1][kx+1];
                    gy += input[y+ky][x+kx] * prewittY[ky+1][kx+1];
                }
            }
            output[y][x] = (int)sqrt(gx*gx + gy*gy);
        }
    }
}

void isotropic_edge_detection(int input[MAX_HEIGHT][MAX_WIDTH], int output[MAX_HEIGHT][MAX_WIDTH], int height, int width) {
    int gx, gy;
    float isotropicX[3][3] = {{-1, 0, 1}, {-sqrt(2), 0, sqrt(2)}, {-1, 0, 1}};
    float isotropicY[3][3] = {{-1, -sqrt(2), -1}, {0, 0, 0}, {1, sqrt(2), 1}};

    for (int y = 1; y < height - 1; y++) {
        for (int x = 1; x < width - 1; x++) {
            gx = gy = 0;
            for (int ky = -1; ky <= 1; ky++) {
                for (int kx = -1; kx <= 1; kx++) {
                    gx += input[y+ky][x+kx] * isotropicX[ky+1][kx+1];
                    gy += input[y+ky][x+kx] * isotropicY[ky+1][kx+1];
                }
            }
            output[y][x] = (int)sqrt(gx*gx + gy*gy);
        }
    }
}

void normalize_image(int image[MAX_HEIGHT][MAX_WIDTH], int height, int width) {
    int max_val = 0;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (image[y][x] > max_val) max_val = image[y][x];
        }
    }
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            image[y][x] = (image[y][x] * 255) / max_val;
        }
    }
}

// rajoutons une fonction de seuillage

/*Le seuillage transformera l'image en une image binaire où les pixels 
au-dessus du seuil seront blancs (255) et ceux en dessous seront noirs (0). 
Cela mettra en évidence les contours les plus forts et supprimera le bruit de fond.*/

void threshold_image(int image[MAX_HEIGHT][MAX_WIDTH], int height, int width, int threshold) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            image[y][x] = (image[y][x] > threshold) ? 255 : 0;
        }
    }
}

void edge_detection(int input[MAX_HEIGHT][MAX_WIDTH], int output[MAX_HEIGHT][MAX_WIDTH], int height, int width, int method, int threshold) {
    switch(method) {
        case 1:
            roberts_edge_detection(input, output, height, width);
            break;
        case 2:
            sobel_edge_detection(input, output, height, width);
            break;
        case 3:
            prewitt_edge_detection(input, output, height, width);
            break;
        case 4:
            isotropic_edge_detection(input, output, height, width);
            break;
        default:
            printf("Méthode non reconnue.\n");
            return;
    }
    normalize_image(output, height, width);
    threshold_image(output, height, width, threshold);
}

void contoursProcessing(int theImageArray[MAX_HEIGHT][MAX_WIDTH], int theImageArrayDup[MAX_HEIGHT][MAX_WIDTH], int height, int width) {
    int n, threshold;
    char* outputFileName;
    
    printf("\n\n************* BIENVENUE DANS VOTRE ESPACE DÉDIÉ AU TRAITEMENT D'IMAGE **************\n");
    printf("Quelle méthode de détection de contours voulez-vous utiliser ?\n\n");
    printf("1. Détection de contours Roberts\n");
    printf("2. Détection de contours Sobel\n");
    printf("3. Détection de contours Prewitt\n");
    printf("4. Détection de contours Isotropique\n");
    printf("\nEntrez le numéro de la méthode que vous voulez appliquer : ");
    scanf("%d", &n);

    printf("Entrez la valeur de seuil (0-255) : ");
    scanf("%d", &threshold);

    switch(n) {
        case 1:
            outputFileName = "body2_roberts_edges.pgm";
            break;
        case 2:
            outputFileName = "body2_sobel_edges.pgm";
            break;
        case 3:
            outputFileName = "body2_prewitt_edges.pgm";
            break;
        case 4:
            outputFileName = "body2_isotropic_edges.pgm";
            break;
        default:
            printf("Méthode non reconnue.\n");
            return;
    }

    edge_detection(theImageArray, theImageArrayDup, height, width, n, threshold);
    
    write_pgm_file_from_array(outputFileName, theImageArrayDup, "# Image des contours", height, width, 255);
    
    printf("Traitement effectué avec succès ! L'image des contours a été sauvegardée sous %s\n", outputFileName);
}




//*********************Segmentation*************************
// Nouvelles fonctions pour la segmentation

// Seuillage global
void global_thresholding(int input[MAX_HEIGHT][MAX_WIDTH], int output[MAX_HEIGHT][MAX_WIDTH], int height, int width, int threshold) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            output[y][x] = (input[y][x] > threshold) ? 255 : 0;
        }
    }
}

// Seuillage local
void local_thresholding(int input[MAX_HEIGHT][MAX_WIDTH], int output[MAX_HEIGHT][MAX_WIDTH], int height, int width, int window_size) {
    int half_window = window_size / 2;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int sum = 0, count = 0;
            for (int wy = -half_window; wy <= half_window; wy++) {
                for (int wx = -half_window; wx <= half_window; wx++) {
                    int ny = y + wy, nx = x + wx;
                    if (ny >= 0 && ny < height && nx >= 0 && nx < width) {
                        sum += input[ny][nx];
                        count++;
                    }
                }
            }
            int local_threshold = sum / count;
            output[y][x] = (input[y][x] > local_threshold) ? 255 : 0;
        }
    }
}

// Seuillage adaptatif
void adaptive_thresholding(int input[MAX_HEIGHT][MAX_WIDTH], int output[MAX_HEIGHT][MAX_WIDTH], int height, int width, int window_size, int c) {
    int half_window = window_size / 2;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int sum = 0, count = 0;
            for (int wy = -half_window; wy <= half_window; wy++) {
                for (int wx = -half_window; wx <= half_window; wx++) {
                    int ny = y + wy, nx = x + wx;
                    if (ny >= 0 && ny < height && nx >= 0 && nx < width) {
                        sum += input[ny][nx];
                        count++;
                    }
                }
            }
            int local_threshold = (sum / count) - c;
            output[y][x] = (input[y][x] > local_threshold) ? 255 : 0;
        }
    }
}

// Algorithme d'Otsu
int otsu_threshold(int input[MAX_HEIGHT][MAX_WIDTH], int height, int width) {
    int histogram[256] = {0};
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            histogram[input[y][x]]++;
        }
    }

    int total = height * width;
    float sum = 0;
    for (int i = 0; i < 256; i++) sum += i * histogram[i];

    float sumB = 0;
    int wB = 0;
    int wF = 0;
    float varMax = 0;
    int threshold = 0;

    for (int t = 0; t < 256; t++) {
        wB += histogram[t];
        if (wB == 0) continue;
        wF = total - wB;
        if (wF == 0) break;

        sumB += t * histogram[t];
        float mB = sumB / wB;
        float mF = (sum - sumB) / wF;

        float varBetween = wB * wF * (mB - mF) * (mB - mF);

        if (varBetween > varMax) {
            varMax = varBetween;
            threshold = t;
        }
    }

    printf("Seuil Otsu trouvé : %d\n", threshold);
    return threshold;
}

void otsu_segmentation(int input[MAX_HEIGHT][MAX_WIDTH], int output[MAX_HEIGHT][MAX_WIDTH], int height, int width) {
    int threshold = otsu_threshold(input, height, width);
    global_thresholding(input, output, height, width, threshold);
}

// Algorithme des k-moyennes
void k_means_segmentation(int input[MAX_HEIGHT][MAX_WIDTH], int output[MAX_HEIGHT][MAX_WIDTH], int height, int width, int k) {
    int centroids[k];
    int new_centroids[k];
    int cluster_sizes[k];
    
    // Initialisation aléatoire des centroïdes
    srand(time(NULL));
    for (int i = 0; i < k; i++) {
        centroids[i] = rand() % 256;
    }
    
    for (int iter = 0; iter < MAX_ITERATIONS; iter++) {
        // Réinitialisation
        for (int i = 0; i < k; i++) {
            new_centroids[i] = 0;
            cluster_sizes[i] = 0;
        }
        
        // Assignation des pixels aux clusters
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                int pixel = input[y][x];
                int min_dist = INT_MAX;
                int cluster = 0;
                
                for (int i = 0; i < k; i++) {
                    int dist = abs(pixel - centroids[i]);
                    if (dist < min_dist) {
                        min_dist = dist;
                        cluster = i;
                    }
                }
                
                output[y][x] = cluster;
                new_centroids[cluster] += pixel;
                cluster_sizes[cluster]++;
            }
        }
        
        // Mise à jour des centroïdes
        int changed = 0;
        for (int i = 0; i < k; i++) {
            if (cluster_sizes[i] > 0) {
                int new_centroid = new_centroids[i] / cluster_sizes[i];
                if (new_centroid != centroids[i]) {
                    centroids[i] = new_centroid;
                    changed = 1;
                }
            }
        }
        
        if (!changed) break;
    }
    
    // Normalisation de la sortie
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            output[y][x] = (output[y][x] * 255) / (k - 1);
        }
    }
}

// Déclaration de la fonction split
void split(int input[MAX_HEIGHT][MAX_WIDTH], int output[MAX_HEIGHT][MAX_WIDTH], int x, int y, int w, int h, int threshold);

// Segmentation par division-fusion
void split_merge_segmentation(int input[MAX_HEIGHT][MAX_WIDTH], int output[MAX_HEIGHT][MAX_WIDTH], int height, int width, int threshold) {
    split(input, output, 0, 0, width, height, threshold);
}

// Définition de la fonction split
void split(int input[MAX_HEIGHT][MAX_WIDTH], int output[MAX_HEIGHT][MAX_WIDTH], int x, int y, int w, int h, int threshold) {
    int sum = 0, min = 255, max = 0;
    for (int i = y; i < y + h; i++) {
        for (int j = x; j < x + w; j++) {
            int pixel = input[i][j];
            sum += pixel;
            if (pixel < min) min = pixel;
            if (pixel > max) max = pixel;
        }
    }
    
    if (max - min > threshold && w > 1 && h > 1) {
        int w2 = w / 2, h2 = h / 2;
        split(input, output, x, y, w2, h2, threshold);
        split(input, output, x + w2, y, w - w2, h2, threshold);
        split(input, output, x, y + h2, w2, h - h2, threshold);
        split(input, output, x + w2, y + h2, w - w2, h - h2, threshold);
    } else {
        int avg = sum / (w * h);
        for (int i = y; i < y + h; i++) {
            for (int j = x; j < x + w; j++) {
                output[i][j] = avg;
            }
        }
    }
}


// Fonction principale de segmentation
void segmentation(int input[MAX_HEIGHT][MAX_WIDTH], int output[MAX_HEIGHT][MAX_WIDTH], int height, int width, int method, int param) {
    switch(method) {
        case 1:
            global_thresholding(input, output, height, width, param);
            break;
        case 2:
            local_thresholding(input, output, height, width, param);
            break;
        case 3:
            adaptive_thresholding(input, output, height, width, param, 2); // c = 2 par défaut
            break;
        case 4:
            otsu_segmentation(input, output, height, width);
            break;
        case 5:
            k_means_segmentation(input, output, height, width, param);
            break;
        case 6:
            split_merge_segmentation(input, output, height, width, param);
            break;
        default:
            printf("Méthode non reconnue.\n");
    }
}

void segmentationProcessing(int theImageArray[MAX_HEIGHT][MAX_WIDTH], int theImageArrayDup[MAX_HEIGHT][MAX_WIDTH], int height, int width) {
    int n, param;
    char* outputFileName;
    
    printf("\n\n************* BIENVENUE DANS VOTRE ESPACE DÉDIÉ À LA SEGMENTATION D'IMAGE **************\n");
    printf("Quelle méthode de segmentation voulez-vous utiliser ?\n\n");
    printf("1. Seuillage global\n");
    printf("2. Seuillage local\n");
    printf("3. Seuillage adaptatif\n");
    printf("4. Seuillage d'Otsu\n");
    printf("5. K-moyennes\n");
    printf("6. Division-fusion\n");
    printf("\nEntrez le numéro de la méthode que vous voulez appliquer : ");
    scanf("%d", &n);

    if (n != 4) {
        printf("Entrez le paramètre (seuil pour global, taille de fenêtre pour local et adaptatif) : ");
        scanf("%d", &param);
    }

    switch(n) {
        case 1:
            outputFileName = "body2_global_segmentation.pgm";
            break;
        case 2:
            outputFileName = "body2_local_segmentation.pgm";
            break;
        case 3:
            outputFileName = "body2_adaptive_segmentation.pgm";
            break;
        case 4:
            outputFileName = "body2_otsu_segmentation.pgm";
            param = 0; // Non utilisé pour Otsu
            break;
        case 5:
            outputFileName = "body2_kmeans_segmentation.pgm";
            break;
        case 6:
            outputFileName = "body2_split_merge_segmentation.pgm";
            break;
        default:
            printf("Méthode non reconnue !\n");
            return;
    }

    segmentation(theImageArray, theImageArrayDup, height, width, n, param);
    
    write_pgm_file_from_array(outputFileName, theImageArrayDup, "# Image segmentée", height, width, 255);
    
    printf("Traitement effectué avec succès ! L'image segmentée a été sauvegardée sous %s\n", outputFileName);
}



//*********************Transformation de Fourier*************************
// Nouvelles fonctions pour la transformé de Fourier

double complex spectralArray[MAX_HEIGHT][MAX_WIDTH];

void fft2D(double complex f[MAX_HEIGHT][MAX_WIDTH], int height, int width) {
    fftw_plan plan = fftw_plan_dft_2d(height, width, (fftw_complex*)f, (fftw_complex*)f, FFTW_FORWARD, FFTW_ESTIMATE);
    fftw_execute(plan);
    fftw_destroy_plan(plan);
}

void ifft2D(double complex F[MAX_HEIGHT][MAX_WIDTH], int height, int width) {
    fftw_plan plan = fftw_plan_dft_2d(height, width, (fftw_complex*)F, (fftw_complex*)F, FFTW_BACKWARD, FFTW_ESTIMATE);
    fftw_execute(plan);
    fftw_destroy_plan(plan);

    for (int i = 0; i < height; i++)
        for (int j = 0; j < width; j++)
            F[i][j] /= height * width;
}

void filtragePasseBas(double complex F[MAX_HEIGHT][MAX_WIDTH], int height, int width, double seuil) {
    int centre_x = height / 2;
    int centre_y = width / 2;
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            double distance = sqrt(pow(i - centre_x, 2) + pow(j - centre_y, 2));
            if (distance > seuil) {
                F[i][j] = 0;
            }
        }
    }
}

void filtragePasseHaut(double complex F[MAX_HEIGHT][MAX_WIDTH], int height, int width, double seuil) {
    int centre_x = height / 2;
    int centre_y = width / 2;
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            double distance = sqrt(pow(i - centre_x, 2) + pow(j - centre_y, 2));
            if (distance < seuil) {
                F[i][j] = 0;
            }
        }
    }
}

void reductionBruit(double complex F[MAX_HEIGHT][MAX_WIDTH], int height, int width, double seuil) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (cabs(F[i][j]) < seuil) {
                F[i][j] = 0;
            }
        }
    }
}

void rehaussementContraste(double complex F[MAX_HEIGHT][MAX_WIDTH], int height, int width, double facteur) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            F[i][j] *= facteur;
        }
    }
}

void traitementSpectral(int input[MAX_HEIGHT][MAX_WIDTH], int output[MAX_HEIGHT][MAX_WIDTH], int height, int width, 
                        void (*filtreSpectral)(double complex[][MAX_WIDTH], int, int, double), double parametre) {
    // Copier l'image dans le tableau spectral
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            spectralArray[i][j] = input[i][j];
        }
    }

    fft2D(spectralArray, height, width);
    filtreSpectral(spectralArray, height, width, parametre);
    ifft2D(spectralArray, height, width);

    // Copier le résultat dans le tableau d'image
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            int val = (int)round(creal(spectralArray[i][j]));
            output[i][j] = (val < 0) ? 0 : (val > 255) ? 255 : val;
        }
    }
}

// Fonction principale de Transformée de Fourier
void FFT(int input[MAX_HEIGHT][MAX_WIDTH], int output[MAX_HEIGHT][MAX_WIDTH], int height, int width, int method) {
    double parametre;
    switch(method) {
        case 1:
            printf("Entrez le seuil pour le filtre passe-bas : ");
            scanf("%lf", &parametre);
            traitementSpectral(input, output, height, width, filtragePasseBas, parametre);
            break;
        case 2:
            printf("Entrez le seuil pour le filtre passe-haut : ");
            scanf("%lf", &parametre);
            traitementSpectral(input, output, height, width, filtragePasseHaut, parametre);
            break;
        case 3:
            printf("Entrez le seuil pour la réduction du bruit : ");
            scanf("%lf", &parametre);
            traitementSpectral(input, output, height, width, reductionBruit, parametre);
            break;
        case 4:
            printf("Entrez le facteur de rehaussement de contraste(ex: 1.2) : ");
            scanf("%lf", &parametre);
            traitementSpectral(input, output, height, width, rehaussementContraste, parametre);
            break;
        default:
            printf("Méthode non reconnue.\n");
    }
}



void transformeFourierProcessing(int theImageArray[MAX_HEIGHT][MAX_WIDTH], int theImageArrayDup[MAX_HEIGHT][MAX_WIDTH], int height, int width) {
    int n;
    char* outputFileName;
    
    printf("\n\n************* BIENVENUE DANS VOTRE ESPACE DÉDIÉ À LA TRANSFORMEE DE FOURIER SUR UNE IMAGE **************\n");
    printf("Quelle méthode de transformée de Fourier voulez-vous utiliser ?\n\n");
    printf("1. Filtrage passe-bas\n");
    printf("2. Filtrage passe-haut\n");
    printf("3. Réduction du bruit\n");
    printf("4. Rehaussement de contraste\n");
    printf("\nEntrer le numéro du traitement que vous voulez appliquer :  ");
    scanf("%d", &n);

    switch(n) {
        case 1:
            outputFileName = "body2_filtrage_passe_bas.pgm";
            break;
        case 2:
            outputFileName = "body2_filtrage_passe_haut.pgm";
            break;
        case 3:
            outputFileName = "body2_reduction_du_bruit.pgm";
            break;
        case 4:
            outputFileName = "body2_rehaussement_du_contraste.pgm";
            break;
        default:
            printf("Réponse invalide, recommencez !\n");
            break;
    }

    FFT(theImageArray, theImageArrayDup, height, width, n);
    
    write_pgm_file_from_array(outputFileName, theImageArrayDup, "# Image transformée", height, width, 255);
    
    printf("Traitement effectué avec succès ! L'image segmentée a été sauvegardée sous %s\n", outputFileName);
}

//*************************Fonction qui appelle tout les traitement***********************
//*************************************************************************************

void imageProcessing(int theImageArray[1025][1025], int theImageArrayDup[1025][1025], int height, int width) {
    int n;
    int choix;
    printf("\n\n************* BIENVENUE DANS VOTRE ESPACE DEDIEE AU TRAITEMENT D'IMAGE **************\n");
    printf("Que voulez vous faire sur l'image chargé ?\n\n");
    printf("1. Luminance d'une image\n");
    printf("2. contraste d'une image\n");
    printf("3. contours d'une image\n");
    printf("4. segmentation d'une image\n");
    printf("5. Transformee de Fourier d'une image\n");
    printf("\nEntrer le numero du traitement dont vous voulez appliquez :  ");
    scanf("%d", &n);

    switch (n){
        case 1:
            luminosity(theImageArray, theImageArrayDup, height, width);
            break;
        case 2:
             do{
                contrastProcessing(theImageArray, theImageArrayDup, height, width);
                printf("\nContinuer ? 1(oui) ou 0 (Retour) :  ");
                scanf("%d", &choix);
            }while (choix != 0 );
            break;
        case 3:
             do{
                contoursProcessing(theImageArray, theImageArrayDup, height, width);
                printf("\nContinuer ? 1(oui) ou 0 (Retour) :  ");
                scanf("%d", &choix);
            }while (choix != 0 );
            break;
        case 4:
            do{
                segmentationProcessing(theImageArray, theImageArrayDup, height, width);
                printf("\nContinuer ? 1(oui) ou 0 (Retour) :  ");
                scanf("%d", &choix);
            }while (choix != 0 );
            break;
        case 5:
            do{
                transformeFourierProcessing(theImageArray, theImageArrayDup, height, width);
                printf("\nContinuer ? 1(oui) ou 0 (Retour) :  ");
                scanf("%d", &choix);
            }while (choix != 0 );
            break;
        default:
            printf("Réponse invalide, recommencer !/n");
            break;
    }
}
//************************************************************
//*********************Main principale************************

int main( void ){
    int height  = 0 ;
    int width = 0 ;
    int maxPixel = 0 ;
    int choix;
    
    //char* pgmInFileName = "balloons.ascii.pgm" ;
    char* pgmInFileName = "body2.ascii.pgm" ;

    // Lecture de l'image dans un tableau
    read_pgm_file_into_array (theImageArray, &height, &width, &maxPixel, pgmInFileName ) ;

    //**** Transformation sur l'image ...
    for(int i = 0; i < 1025; i++){
        for(int j = 0; j < MAX_WIDTH; j++){
            theImageArrayDup[i][j] = theImageArray[i][j];
        }
    }
    do{
        imageProcessing(theImageArray, theImageArrayDup,height,width);
        printf("\nContinuer ? 1(oui) ou 0(exit) :  "); 
        scanf("%d", &choix);
    }while (choix != 0 );
    return 0 ;
}



