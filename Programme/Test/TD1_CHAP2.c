#include <stdio.h>
#include <string.h>


void saisi_Fichier(){
    int entier;
    FILE * fichier1;
    fichier1 = fopen("fichier1.txt", "w");
    for (int i = 0; i < 10; i++){
        printf("Saisir un entier");
        scanf("%d",&entier);
        fprintf(fichier1,"%d\n",entier);

    }
    
}

int elem[10];

void interpreter_fichier(){
    int entier;
    float moyenne = 0;
    FILE * fichier1;
    fichier1 = fopen("fichier1.txt", "r");
    for (int i = 0; i < 10; i++){
        fscanf(fichier1, "%d", &entier);
        elem[i] = entier;
        moyenne += elem[i];
    }
    moyenne = moyenne/10;
    printf("%.2f",moyenne);
}

void interpreter_fichier1(){
    int entier;
    float moyenne = 0;
    FILE * fichier1;
    fichier1 = fopen("fichier1.txt", "r");
    for (int i = 0; i < 10; i++){
        fscanf(fichier1, "%d", &entier);
        moyenne += entier;
    }
    moyenne = moyenne/10;
    printf("%.2f",moyenne);
}

void saisi_couleurs_Fichier(){
    int entier = 0;
    FILE * fichier2;
    fichier2 = fopen("fichier2.txt", "w");
    while (entier >= 0) {
        for (int i = 0; i < 3; i++){
            printf("Saisir un entier");
            scanf("%d",&entier);
            fprintf(fichier2,"%d",entier);
            fprintf(fichier2,".");
        }
        fprintf(fichier2,"\n");
    }
    
}

void nb_couleurs(){
    int entier = 0;
    char line;
    FILE * fichier2;
    fichier2 = fopen("fichier2.txt", "r");
    while (!feof(fichier2)) {
        fscanf(fichier2, "%s", line);
        entier += 1;
    }
    printf("%d\n",entier);
}


int main(int argc, char *argv[]) {
    int choix;

    do {
        printf("1. Executer la fonction n°1\n");
        printf("2. Executer la fonction n°2\n");
        printf("3. Executer la fonction n°3\n");
        printf("4. Executer la fonction n°4\n");
        printf("5. Executer la fonction n°5\n");
        printf("6. Quitter le programme\n");
        printf("Entrez votre choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1:
                //Fonction 1
                saisi_Fichier();
                break;
            case 2:
                //Fonction 2
                interpreter_fichier();
                break;
            case 3: 
                //Fonction 3
                interpreter_fichier1();
                break;
            case 4:
                //Fonction 4
                saisi_couleurs_Fichier();
                break;
            case 5:
                // Fonction 5
                nb_couleurs();
                break;
            case 6:
                printf("Au revoir !\n");
                break;
            default:
                printf("Choix invalide. Veuillez réessayer.\n");
                break;
        }
    } while (choix != 6);

    return 0;
}
