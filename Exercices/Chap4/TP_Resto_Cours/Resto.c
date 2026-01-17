#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_COMMANDS 50
#define MAX_NAME_LEN 30

typedef struct Produit {
    char *nom;
    float prix;
    int calories;
} Produit;

typedef struct Commande {
    char nom_client[MAX_NAME_LEN];
    Produit produit;
    int qt_prod;
} Commande;

// Initialisation des variables
Produit lesProduits[MAX_PRODUCTS];
Commande lesCommandes[MAX_COMMANDS];
int nb_Produits = 0;
int nb_commandes = 0;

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
    char nom_client[MAX_NAME_LEN];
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
    if (nb_commandes < MAX_COMMANDS) {
        strcpy(lesCommandes[nb_commandes].nom_client, nom_client);
        lesCommandes[nb_commandes].produit = lesProduits[choix];
        lesCommandes[nb_commandes].qt_prod = qt_prod;
        nb_commandes++;
        printf("Commande enregistrée avec succès !\n");
    } else {
        printf("Erreur : Le tableau des commandes est plein. Impossible d'enregistrer une nouvelle commande.\n");
    }
}

void afficher_recapitulatif_client(char nom_client[MAX_NAME_LEN]) {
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
    int clients_affiches[MAX_COMMANDS] = {0};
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

void saveDefaultProducts() {
    FILE *file = fopen("lesproduits.txt", "w");
    if (!file) {
        perror("Erreur d'ouverture du fichier");
        return;
    }

    fprintf(file, "frites,2.5,250\n");
    fprintf(file, "BigMac,10.5,400\n");
    fprintf(file, "CheeseBurger,9.3,340\n");
    fprintf(file, "Entrecote,15,300\n");
    fprintf(file, "Moussaka,13,250\n");
    fprintf(file, "Pizza,12.0,500\n");
    fprintf(file, "Tacos,8.5,350\n");
    fprintf(file, "Kebab,7.5,330\n");
    fprintf(file, "Salade Cesar,10.0,220\n");
    fprintf(file, "Nuggets,6.0,150\n");
    fprintf(file, "HotDog,5.0,200\n");
    fprintf(file, "CroqueMonsieur,4.5,180\n");
    fprintf(file, "Lasagne,11.0,370\n");
    fprintf(file, "Raviolis,9.2,300\n");
    fprintf(file, "Poulet Roti,14.0,600\n");
    fprintf(file, "Cordon Bleu,8.0,400\n");
    fprintf(file, "Steak Frites,18.0,450\n");
    fprintf(file, "Poisson Pané,12.5,250\n");
    fprintf(file, "Paella,16.0,480\n");
    fprintf(file, "Sushi Box,20.0,300\n");

    fclose(file);
}

void loadProducts() {
    FILE *file = fopen("lesproduits.txt", "r");
    if (!file) {
        perror("Erreur d'ouverture du fichier");
        return;
    }

    nb_Produits = 0;
    char line[100];
    while (fgets(line, sizeof(line), file)) {
        lesProduits[nb_Produits].nom = malloc(MAX_NAME_LEN);
        sscanf(line, "%[^,],%f,%d\n", lesProduits[nb_Produits].nom, &lesProduits[nb_Produits].prix, &lesProduits[nb_Produits].calories);
        nb_Produits++;
    }

    fclose(file);
}

void addProduct() {
    char nom[MAX_NAME_LEN];
    float prix;
    int calories;

    printf("Nom du produit : ");
    scanf("%s", nom);
    printf("Prix du produit : ");
    scanf("%f", &prix);
    printf("Calories du produit : ");
    scanf("%d", &calories);

    FILE *file = fopen("lesproduits.txt", "a");
    if (!file) {
        perror("Erreur d'ouverture du fichier");
        return;
    }

    fprintf(file, "%s,%.2f,%d\n", nom, prix, calories);
    fclose(file);
}

void deleteProduct() {
    loadProducts();
    int i;
    for (i = 0; i < nb_Produits; i++) {
        printf("%d. %s - %.2f - %d\n", i + 1, lesProduits[i].nom, lesProduits[i].prix, lesProduits[i].calories);
    }

    int choice;
    printf("Numéro du produit à supprimer : ");
    scanf("%d", &choice);

    if (choice < 1 || choice > nb_Produits) {
        printf("Choix invalide.\n");
        return;
    }

    FILE *file = fopen("lesproduits.txt", "w");
    if (!file) {
        perror("Erreur d'ouverture du fichier");
        return;
    }

    for (i = 0; i < nb_Produits; i++) {
        if (i != choice - 1) {
            fprintf(file, "%s,%.2f,%d\n", lesProduits[i].nom, lesProduits[i].prix, lesProduits[i].calories);
        } else {
            free(lesProduits[i].nom);
        }
    }

    fclose(file);
}

void exportToHTML(const char *filename) {
    loadProducts();

    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Erreur d'ouverture du fichier");
        return;
    }

    fprintf(file, "<html>\n<head>\n<title>Carte du Restaurant</title>\n</head>\n<body>\n");
    fprintf(file, "<h1>Carte du Restaurant</h1>\n<ul>\n");

    for (int i = 0; i < nb_Produits; i++) {
        fprintf(file, "<li>%s - %.2f€ - %d calories</li>\n", lesProduits[i].nom, lesProduits[i].prix, lesProduits[i].calories);
    }

    fprintf(file, "</ul>\n</body>\n</html>\n");
    fclose(file);
}

void modifyProductName() {
    loadProducts();
    int i;
    for (i = 0; i < nb_Produits; i++) {
        printf("%d. %s - %.2f - %d\n", i + 1, lesProduits[i].nom, lesProduits[i].prix, lesProduits[i].calories);
    }

    int choice;
    printf("Numéro du produit à modifier : ");
    scanf("%d", &choice);

    if (choice < 1 || choice > nb_Produits) {
        printf("Choix invalide.\n");
        return;
    }

    char nouveau_nom[MAX_NAME_LEN];
    printf("Entrez le nouveau nom : ");
    scanf("%s", nouveau_nom);

    FILE *file = fopen("lesproduits.txt", "w");
    if (!file) {
        perror("Erreur d'ouverture du fichier");
        return;
    }

    for (i = 0; i < nb_Produits; i++) {
        if (i == choice - 1) {
            strcpy(lesProduits[i].nom, nouveau_nom);
        }
        fprintf(file, "%s,%.2f,%d\n", lesProduits[i].nom, lesProduits[i].prix, lesProduits[i].calories);
    }

    fclose(file);
}

Produit* rechercherProduitExact(char* nom) {
    for (int i = 0; i < nb_Produits; i++) {
        if (strcmp(lesProduits[i].nom, nom) == 0) {
            return &lesProduits[i];
        }
    }
    return NULL;
}

int containsSubstring(char* str, char* substr) {
    int len_str = strlen(str);
    int len_substr = strlen(substr);

    for (int i = 0; i <= len_str - len_substr; i++) {
        if (strncmp(&str[i], substr, len_substr) == 0) {
            return 1; 
        }
    }
    return 0; 
}

Produit* rechercherProduitApproximatif(char* mot) {
    for (int i = 0; i < nb_Produits; i++) {
        if (containsSubstring(lesProduits[i].nom, mot)) {
            return &lesProduits[i];
        }
    }
    return NULL;
}

int main() {
    int choix;

    do {
        printf("Menu :\n");
        printf("1. Enregistrer les valeurs par défaut\n");
        printf("2. Charger les produits\n");
        printf("3. Afficher le menu\n");
        printf("4. Prendre une commande\n");
        printf("5. Afficher le récapitulatif des commandes pour un client\n");
        printf("6. Ajouter un produit\n");
        printf("7. Supprimer un produit\n");
        printf("8. Exporter la carte en HTML\n");
        printf("9. Modifier le nom d'un produit\n");
        printf("10. Rechercher un produit (exact)\n");
        printf("11. Rechercher un produit (approximatif)\n");
        printf("12. Quitter\n");
        printf("Entrez votre choix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1:
                saveDefaultProducts();
                break;
            case 2:
                loadProducts();
                break;
            case 3:
                afficher_menu();
                break;
            case 4:
                prendre_commande();
                break;
            case 5: {
                char nom_client[MAX_NAME_LEN];
                printf("Entrez le nom du client : ");
                scanf("%s", nom_client);
                afficher_recapitulatif_client(nom_client);
                break;
            }
            case 6:
                addProduct();
                break;
            case 7:
                deleteProduct();
                break;
            case 8: {
                char filename[100];
                printf("Nom du fichier HTML : ");
                scanf("%s", filename);
                exportToHTML(filename);
                break;
            }
            case 9:
                modifyProductName();
                break;
            case 10: {
                char nom[MAX_NAME_LEN];
                printf("Entrez le nom du produit : ");
                scanf("%s", nom);
                Produit* prod = rechercherProduitExact(nom);
                if (prod) {
                    afficher_Produit(*prod);
                } else {
                    printf("Produit non trouvé.\n");
                }
                break;
            }
            case 11: {
                char mot[MAX_NAME_LEN];
                printf("Entrez le mot à rechercher : ");
                scanf("%s", mot);
                Produit* prod = rechercherProduitApproximatif(mot);
                if (prod) {
                    afficher_Produit(*prod);
                } else {
                    printf("Produit non trouvé.\n");
                }
                break;
            }
            case 12:
                printf("Au revoir !\n");
                break;
            default:
                printf("Choix invalide. Veuillez réessayer.\n");
        }
    } while (choix != 12);

    return 0;
}