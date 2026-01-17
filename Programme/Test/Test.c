#include <stdio.h>  /* scanf(), printf(), fopen(), fscanf(), fprintf(), fclose(), … */
#include <stdlib.h> /* exit(), …, avec exit(1) pour échec ouverture du fichier */
#include <string.h> /* strcpy() */
#define TAILLETAB 5

int main(int argc, char const *argv[]) 
{
    char nom[20];
    char prenom[20];
    float notes[TAILLETAB];
    double notes2[TAILLETAB];
    int i;
    double saisie;
    int var2 = -1;      // Initialisation correcte
    double nb_notes_sup = 0; // Initialisation correcte

    // Saisie du nom et du prénom
    printf("Saisir le nom et le prenom de l'etudiant separes par un espace : ");
    scanf("%s %s", nom, prenom);

    // Affichage des caractères et de leur valeur ASCII pour le nom
    for (i = 0; i < strlen(nom); i++) {
        printf("%c => %d \n", nom[i], nom[i]);
    }

    // Saisie des notes (tableau float)
    for (i = 0; i < TAILLETAB; i++) {
        printf("Saisir note %d : ", i);
        scanf("%f", &(notes[i]));
    }

    // Saisie des notes2 (tableau double)
    for (i = 0; i < TAILLETAB; i++) {
        printf("Saisir note2 %d : ", i);
        scanf("%lf", &saisie);
        notes2[i] = saisie;
    }

    // Affichage des notes
    printf("Etudiant : %s %s \n", prenom, nom);
    for (i = 0; i < TAILLETAB; i++) {
        printf("Note : %f \n", notes[i]);
    }

    printf("Etudiant : %s %s \n", prenom, nom);
    for (i = 0; i < TAILLETAB; i++) {
        printf("Note2 : %lf \n", notes2[i]);
    }

    // Recherche de la première note égale à var1
    float var1 = 10.0;
    i = 0;
    while (var2 == -1 && i < TAILLETAB) {
        if (notes[i] == var1) {
            var2 = i;
        }
        i++;
    }

    // Calcul du nombre de notes supérieures à var1
    i = 0;  // Réinitialisation de i
    while (i < TAILLETAB) {
        if (notes[i] > var1) {
            nb_notes_sup += 1;
        }
        i++;
    }

    // Affichage des résultats
    if (var2 != -1) {
        printf("%f trouvé à l'indice %d\n", var1, var2);
    } else {
        printf("%f non trouvé dans les notes\n", var1);
    }
    printf("Nombre de notes supérieures à %f : %lf\n", var1, nb_notes_sup);

    return 0;
}
