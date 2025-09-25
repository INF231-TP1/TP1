#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "tp1.h"

int main() {
    printf("\t\tBIENVENUE SUR LE MENU\n");
    char input[100];
    char n;
    
    do {
        printf("0- Quitter\n1- Somme de matrices\n2- Produit de matrices\n3- Recherche séquentiel dans un tableau\n4- a × b pour a,b > 0\n5- Tester si un tableau est trié\n6- Le médian dans un tableau\n7- Inverser un tableau\n8- Produits vectoriel\n9- Produits vecteur × matrices\n");
        printf("Entrez le chiffre correspondant à votre choix : ");
        
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }
        
        if (strlen(input) > 2 || (strlen(input) == 1 && input[0] == '\n')) {
            printf("Erreur ! Veuillez entrer un seul caractère.\n");
            continue;
        }
        
        n = input[0];
        
        switch(n) {
            case '1': sommeMatrices(); break;
            case '2': produitMatrices(); break;
            case '3': rechercheSequentielle(); break;
            case '4': multiplicationAB(); break;
            case '5': testerTableauTrie(); break;
            case '6': medianTableau(); break;
            case '7': inverserTableau(); break;
            case '8': produitVectoriel(); break;
            case '9': produitVecteurMatrice(); break;
            case '0': printf("Au Revoir !\n"); break;
            default: printf("Erreur ! Veuillez choisir une option valable.\n");
        }
        printf("\n");
    } while(n != '0');
    
    return 0;
}
