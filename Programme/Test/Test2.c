#include <stdio.h>
#include <string.h>

// Initialisation des struct
typedef struct Produit {
    unsigned char nom[30];
    float prix;
    int calories;
} Produit;

typedef struct Commande {
    char nom_client[30];
    Produit produit;
    int qt_prod;
} Commande;

// Initialisation des variables
int nb_Produits = 20;
Produit lesProduits[20] = {
    {"frites", 2.5, 250}, {"BigMac", 10.5, 400}, {"CheeseBurger", 9.3, 340},
    {"Entrecote", 15, 300}, {"Moussaka", 13, 250}, {"Pizza", 12.0, 500},
    {"Tacos", 8.5, 350}, {"Kebab", 7.5, 330}, {"Salade Cesar", 10.0, 220},
    {"Nuggets", 6.0, 150}, {"HotDog", 5.0, 200}, {"CroqueMonsieur", 4.5, 180},
    {"Lasagne", 11.0, 370}, {"Raviolis", 9.2, 300}, {"Poulet Roti", 14.0, 600},
    {"Cordon Bleu", 8.0, 400}, {"Steak Frites", 18.0, 450}, {"Poisson Pané", 12.5, 250},
    {"Paella", 16.0, 480}, {"Sushi Box", 20.0, 300}
};

int nb_commandes = 0;
Commande lesCommandes[50];

// Fonctions
void afficher_Produit(Produit prod) {
    printf("Nom: %s, Prix: %.2f, Calories: %d\n", prod.nom, prod.prix, prod.calories);
}

void afficher_menu() {
    printf("Affichage du Menu : \n");
    for (int i = 0; i < nb_Produits; i++) {
        afficher_Produit(lesProduits[i]);
    }
}

void prendre_commande() {
    char nom_client[30];
    int choix, qt_prod;

    // Demander le nom du client
    printf("Entrez le nom du client : ");
    scanf("%s", nom_client);

    // Afficher la liste des plats disponibles
    afficher_menu();

    // Demander au client de choisir un plat et la quantité
    printf("Entrez le numéro du plat que vous souhaitez commander (0-%d) : ", nb_Produits - 1);
    scanf("%d", &choix);

    if (choix < 0 || choix >= nb_Produits) {
        printf("Choix invalide.\n");
        return;
    }

    printf("Entrez la quantité souhaitée : ");
    scanf("%d", &qt_prod);

    // Enregistrer la commande
    if (nb_commandes < 50) {
        strcpy(lesCommandes[nb_commandes].nom_client, nom_client);
        lesCommandes[nb_commandes].produit = lesProduits[choix];
        lesCommandes[nb_commandes].qt_prod = qt_prod;
        nb_commandes++;
        printf("Commande enregistrée avec succès !\n");
    } else {
        printf("Erreur : Le tableau des commandes est plein. Impossible d'enregistrer une nouvelle commande.\n");
    }
}

void afficher_recapitulatif_client(char nom_client[30]) {
    printf("Récapitulatif des commandes pour le client %s :\n", nom_client);
    for (int i = 0; i < nb_commandes; i++) {
        if (strcmp(lesCommandes[i].nom_client, nom_client) == 0) {
            printf("Produit: %s, Quantité: %d, Prix unitaire: %.2f, Calories: %d\n",
                   lesCommandes[i].produit.nom, lesCommandes[i].qt_prod, lesCommandes[i].produit.prix, lesCommandes[i].produit.calories);
        }
    }
}

void afficher_liste_clients() {
    printf("Liste des clients ayant passé commande :\n");
    int clients_affiches[50] = {0};  // Tableau pour suivre les clients déjà affichés
    int nb_clients_affiches = 0;

    for (int i = 0; i < nb_commandes; i++) {
        int client_deja_affiche = 0;
        for (int j = 0; j < nb_clients_affiches; j++) {
            if (strcmp(lesCommandes[i].nom_client, lesCommandes[clients_affiches[j]].nom_client) == 0) {
                client_deja_affiche = 1;
                break;
            }
        }
        if (!client_deja_affiche) {
            printf("%s\n", lesCommandes[i].nom_client);
            clients_affiches[nb_clients_affiches] = i;
            nb_clients_affiches++;
        }
    }
}

int main(int argc, char *argv[]) {
    int choix;

    do {
        printf("1. Afficher le menu\n");
        printf("2. Prendre une commande\n");
        printf("3. Afficher le récapitulatif des commandes pour un client\n");
        printf("4. Quitter\n");
        printf("Entrez votre choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1:
                afficher_menu();
                break;
            case 2:
                prendre_commande();
                break;
            case 3: {
                char nom_client[30];
                printf("Entrez le nom du client : ");
                scanf("%s", nom_client);
                afficher_recapitulatif_client(nom_client);
                break;
            }
            case 4:
                printf("Au revoir !\n");
                break;
            default:
                printf("Choix invalide. Veuillez réessayer.\n");
        }
    } while (choix != 4);

    return 0;
}
