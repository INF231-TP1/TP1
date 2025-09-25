#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <string.h>
#include <errno.h>
#include "tp1.h"

#define MAX 100

int lireEntier(const char* message, int min, int max) {
    char buffer[100];
    long valeurLong;
    char *endptr;
    
    do {
        printf("%s", message);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Erreur de lecture.\n");
            continue;
        }
        
        // Supprimer le saut de ligne
        buffer[strcspn(buffer, "\n")] = '\0';
        
        // Convertir en long
        errno = 0;
        valeurLong = strtol(buffer, &endptr, 10);
        
        // Vérifications
        if (endptr == buffer) {
            printf("Erreur: Veuillez entrer un nombre entier valide.\n");
        } else if (*endptr != '\0') {
            printf("Erreur: Caractères supplémentaires non autorisés.\n");
        } else if (errno == ERANGE || valeurLong < min || valeurLong > max) {
            printf("Erreur: La valeur doit être entre %d et %d.\n", min, max);
        } else {
            return (int)valeurLong;
        }
    } while (1);
}

void sommeMatrices() {
    int A[MAX][MAX], B[MAX][MAX], C[MAX][MAX];
    int lignes, colonnes;
    
    lignes = lireEntier("Nombre de lignes: ", 1, MAX);
    colonnes = lireEntier("Nombre de colonnes: ", 1, MAX);
    
    printf("Matrice A:\n");
    for(int i = 0; i < lignes; i++) {
        for(int j = 0; j < colonnes; j++) {
            char message[50];
            sprintf(message, "A[%d][%d] = ", i, j);
            A[i][j] = lireEntier(message, -1000, 1000);
        }
    }
    
    printf("Matrice B:\n");
    for(int i = 0; i < lignes; i++) {
        for(int j = 0; j < colonnes; j++) {
            char message[50];
            sprintf(message, "B[%d][%d] = ", i, j);
            B[i][j] = lireEntier(message, -1000, 1000);
        }
    }
    
    for(int i = 0; i < lignes; i++) {
        for(int j = 0; j < colonnes; j++) {
            C[i][j] = A[i][j] + B[i][j];
        }
    }
    
    printf("Résultat A+B:\n");
    for(int i = 0; i < lignes; i++) {
        for(int j = 0; j < colonnes; j++) {
            printf("%d\t", C[i][j]);
        }
        printf("\n");
    }
}

void produitMatrices() {
    int A[MAX][MAX], B[MAX][MAX], C[MAX][MAX];
    int l1, c1, l2, c2;
    
    l1 = lireEntier("Dimensions matrice A - lignes: ", 1, MAX);
    c1 = lireEntier("Dimensions matrice A - colonnes: ", 1, MAX);
    l2 = lireEntier("Dimensions matrice B - lignes: ", 1, MAX);
    c2 = lireEntier("Dimensions matrice B - colonnes: ", 1, MAX);
    
    if(c1 != l2) {
        printf("Dimensions incompatibles! Le nombre de colonnes de A doit être égal au nombre de lignes de B.\n");
        return;
    }
    
    printf("Matrice A:\n");
    for(int i = 0; i < l1; i++) {
        for(int j = 0; j < c1; j++) {
            char message[50];
            sprintf(message, "A[%d][%d] = ", i, j);
            A[i][j] = lireEntier(message, -1000, 1000);
        }
    }
    
    printf("Matrice B:\n");
    for(int i = 0; i < l2; i++) {
        for(int j = 0; j < c2; j++) {
            char message[50];
            sprintf(message, "B[%d][%d] = ", i, j);
            B[i][j] = lireEntier(message, -1000, 1000);
        }
    }
    
    for(int i = 0; i < l1; i++) {
        for(int j = 0; j < c2; j++) {
            C[i][j] = 0;
            for(int k = 0; k < c1; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    
    printf("Résultat A*B:\n");
    for(int i = 0; i < l1; i++) {
        for(int j = 0; j < c2; j++) {
            printf("%d\t", C[i][j]);
        }
        printf("\n");
    }
}

void rechercheSequentielle() {
    int tableau[MAX], taille, valeur;
    
    taille = lireEntier("Taille du tableau: ", 1, MAX);
    
    printf("Éléments du tableau:\n");
    for(int i = 0; i < taille; i++) {
        char message[50];
        sprintf(message, "Element %d: ", i);
        tableau[i] = lireEntier(message, -1000, 1000);
    }
    
    valeur = lireEntier("Valeur à rechercher: ", -1000, 1000);
    
    for(int i = 0; i < taille; i++) {
        if(tableau[i] == valeur) {
            printf("%d trouvé à la position %d\n", valeur, i);
            return;
        }
    }
    printf("%d non trouvé dans le tableau\n", valeur);
}

void multiplicationAB() {
    int a, b, resultat = 0;
    
    a = lireEntier("Entrez a (positif): ", 1, 1000);
    b = lireEntier("Entrez b (positif): ", 1, 1000);
    
    for(int i = 0; i < b; i++) {
        resultat += a;
    }
    
    printf("%d × %d = %d\n", a, b, resultat);
}

void testerTableauTrie() {
    int tableau[MAX], taille;
    int croissant = 1, decroissant = 1;
    
    taille = lireEntier("Taille du tableau: ", 1, MAX);
    
    printf("Éléments du tableau:\n");
    for(int i = 0; i < taille; i++) {
        char message[50];
        sprintf(message, "Element %d: ", i);
        tableau[i] = lireEntier(message, -1000, 1000);
    }
    
    for(int i = 0; i < taille-1; i++) {
        if(tableau[i] > tableau[i+1]) {
            croissant = 0;
        }
        if(tableau[i] < tableau[i+1]) {
            decroissant = 0;
        }
    }
    
    if(croissant) {
        printf("Le tableau est trié par ordre croissant.\n");
    } else if(decroissant) {
        printf("Le tableau est trié par ordre décroissant.\n");
    } else {
        printf("Le tableau n'est pas trié.\n");
    }
}

void medianTableau() {
    int tableau[MAX], taille;
    
    taille = lireEntier("Taille du tableau: ", 1, MAX);
    
    printf("Éléments du tableau:\n");
    for(int i = 0; i < taille; i++) {
        char message[50];
        sprintf(message, "Element %d: ", i);
        tableau[i] = lireEntier(message, -1000, 1000);
    }
    
    // Tri par sélection
    for(int i = 0; i < taille-1; i++) {
        int min_idx = i;
        for(int j = i+1; j < taille; j++) {
            if(tableau[j] < tableau[min_idx]) {
                min_idx = j;
            }
        }
        
        int temp = tableau[i];
        tableau[i] = tableau[min_idx];
        tableau[min_idx] = temp;
    }
    
    if(taille % 2 == 1) {
        printf("Médian: %d\n", tableau[taille/2]);
    } else {
        printf("Médian: %.1f\n", (tableau[taille/2-1] + tableau[taille/2]) / 2.0);
    }
}

void inverserTableau() {
    int tableau[MAX], taille;
    
    taille = lireEntier("Taille du tableau: ", 1, MAX);
    
    printf("Éléments du tableau:\n");
    for(int i = 0; i < taille; i++) {
        char message[50];
        sprintf(message, "Element %d: ", i);
        tableau[i] = lireEntier(message, -1000, 1000);
    }
    
    for(int i = 0; i < taille/2; i++) {
        int temp = tableau[i];
        tableau[i] = tableau[taille-1-i];
        tableau[taille-1-i] = temp;
    }
    
    printf("Tableau inversé:\n");
    for(int i = 0; i < taille; i++) {
        printf("%d ", tableau[i]);
    }
    printf("\n");
}

void produitVectoriel() {
    int U[3], V[3], W[3];
    
    printf("Vecteur U:\n");
    U[0] = lireEntier("Composante x: ", -1000, 1000);
    U[1] = lireEntier("Composante y: ", -1000, 1000);
    U[2] = lireEntier("Composante z: ", -1000, 1000);
    
    printf("Vecteur V:\n");
    V[0] = lireEntier("Composante x: ", -1000, 1000);
    V[1] = lireEntier("Composante y: ", -1000, 1000);
    V[2] = lireEntier("Composante z: ", -1000, 1000);
    
    W[0] = U[1]*V[2] - U[2]*V[1];
    W[1] = U[2]*V[0] - U[0]*V[2];
    W[2] = U[0]*V[1] - U[1]*V[0];
    
    printf("U × V = (%d, %d, %d)\n", W[0], W[1], W[2]);
}

void produitVecteurMatrice() {
    int vecteur[MAX], matrice[MAX][MAX], resultat[MAX];
    int taille, lignes, colonnes;
    
    taille = lireEntier("Taille du vecteur: ", 1, MAX);
    
    printf("Éléments du vecteur:\n");
    for(int i = 0; i < taille; i++) {
        char message[50];
        sprintf(message, "Element %d: ", i);
        vecteur[i] = lireEntier(message, -1000, 1000);
    }
    
    lignes = lireEntier("Nombre de lignes de la matrice: ", 1, MAX);
    colonnes = lireEntier("Nombre de colonnes de la matrice: ", 1, MAX);
    
    if(taille != colonnes) {
        printf("Dimensions incompatibles! La taille du vecteur doit être égale au nombre de colonnes de la matrice.\n");
        return;
    }
    
    printf("Éléments de la matrice:\n");
    for(int i = 0; i < lignes; i++) {
        for(int j = 0; j < colonnes; j++) {
            char message[50];
            sprintf(message, "M[%d][%d] = ", i, j);
            matrice[i][j] = lireEntier(message, -1000, 1000);
        }
    }
    
    for(int i = 0; i < lignes; i++) {
        resultat[i] = 0;
        for(int j = 0; j < colonnes; j++) {
            resultat[i] += vecteur[j] * matrice[i][j];
        }
    }
    
    printf("Résultat vecteur × matrice:\n");
    for(int i = 0; i < lignes; i++) {
        printf("%d ", resultat[i]);
    }
    printf("\n");
}
