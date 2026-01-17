#include<stdio.h> //printf et scanf
#include<string.h> //strcpy
#include<stdbool.h>

//Declaration des variables -- Ex1
typedef struct produit {
	char nomP[50] ;
	float prixP ;
	int calorieP ;
}T_produit;

typedef struct commande {
	T_produit unProduit ;
	int quantite ;
	char nom_client[50] ;
}T_commande;

int nbProduit=9;
int nbCommandes=10;

T_produit lesProduits[20]={{"frites",2.5, 250},
                            {"bigmac",10.5, 400},
                            {"Cheese burger",9.3, 340},
                            {"Entrecote", 15.0, 300},
                            {"Moussaka", 13.0, 250},
                            {"Parmentier de canard", 12.5, 450},
                            {"Gratin de courgettes", 10.0, 180},
                            {"Poulet épicé", 11.0, 300},
                            {"Flan pâtissier", 5.0, 230},
                            {"Roulé à la cannelle", 4.0, 340}};


T_commande lesCommandes[50]={
    {{"Cheese burger", 9.3, 340}, 2, "Pierre"},
    {{"Bigmac", 10.5, 400}, 1, "Julie"},
    {{"Entrecote", 15.0, 300}, 3, "Martin"},
    {{"Flan pâtissier", 5.0, 230}, 4, "Sophie"},
    {{"Roulé à la cannelle", 4.0, 340}, 2, "Laura"},
    {{"Poulet épicé", 11.0, 300}, 1, "Alex"},
    {{"Moussaka", 13.0, 250}, 1, "Nicolas"},
    {{"Parmentier de canard", 12.5, 450}, 2, "Lucie"},
    {{"Gratin de courgettes", 10.0, 180}, 1, "Camille"},
    {{"Frites", 2.5, 250}, 3, "Thomas"}
};

void afficherCarte(){
    for (int i=0;i<nbProduit;i++){
        printf("Produit numero %d \nnom: %s, prix: %f€, calories: %d\n",i,lesProduits[i].nomP,lesProduits[i].prixP,lesProduits[i].calorieP);
    }
}


void produitFourchette(float inf, float sup){
    int compte=0;
    for (int i=0;i<nbProduit;i++){
        if (lesProduits[i].prixP<=sup && lesProduits[i].prixP>=inf){
            compte ++;
            printf("Produit numero %d \nnom: %s, prix: %f€, calories: %d\n",i,lesProduits[i].nomP,lesProduits[i].prixP,lesProduits[i].calorieP);
        }
    }
    if (compte==0){
        printf("Aucun produit trouve dans cette fourchette de prix\n");
    }else{
        printf("Total de resultat : %d\n",compte);
    }
};

T_produit Produit_moinsCher(){
    T_produit moinsCher=lesProduits[0];

    for (int i=0;i<nbProduit;i++){
        if (lesProduits[i].prixP<moinsCher.prixP){
            moinsCher = lesProduits[i];
        }
    }
    return moinsCher;
};

T_produit Produit_plusCalorique(){
    T_produit plusCalorique=lesProduits[0];

    for (int i=0;i<nbProduit;i++){
        if (lesProduits[i].calorieP>plusCalorique.calorieP){
            plusCalorique = lesProduits[i];
        }
    }
    return plusCalorique;
};

void ajouterProduit() {
    if (nbProduit < 20) { 
    T_produit nouveauProduit;
    
    printf("Entrez le nom du produit : ");
    scanf("%s", nouveauProduit.nomP);

    printf("Entrez le prix du produit : ");
    scanf("%f", &nouveauProduit.prixP);

    printf("Entrez le nombre de calories du produit : ");
    scanf("%d", &nouveauProduit.calorieP);

    lesProduits[nbProduit] = nouveauProduit;
    nbProduit++;
    printf("Produit ajoute\n");
    }else{
        printf("Liste pleine, impossible d'ajouter un produit\n");
    }
}

void fonctionCommande(){
    int choixU;
    printf("Que voulez vous faire?\n");
    printf("Tapez 1 pour afficher la carte. \nTapez 2 pour prendre une commande.\n");   

    scanf("%d", &choixU);
    if (choixU == 1){
        afficherCarte();
    }
    else if (choixU == 2){
        if (nbCommandes>50){
            printf("Trop de commandes en cours, réessayez plus tard.");
        }
        else{        
            int nbDeCommandes;
            printf("Combien de produits distincts voulez vous commander?");
            scanf("%d", &nbDeCommandes);
            char nomClient[200];
            printf("Comment vous appelez vous?");
            scanf("%s",nomClient);

            for (int i=0; i<nbDeCommandes; i++){

                int choixProd;
                int quantiteProd = 0;

                printf("Quel est le numéro du produit que vous voulez commander?");
                scanf("%d", &choixProd);

                printf("Combien voulez-vous en commander?");
                scanf("%d", &quantiteProd);

                strcpy(lesCommandes[nbCommandes].nom_client, nomClient);

                lesCommandes[nbCommandes].unProduit = lesProduits[choixProd];
                lesCommandes[nbCommandes].quantite = quantiteProd; 
                nbCommandes ++;

                printf("Vous avez donc commandé %d fois ce produit, au nom de %s", choixProd, nomClient);}
        }
    }
}

bool compStr(char nom1[20], char nom2[20]) {
    int i = 0;
    while (nom1[i] != '\0' && nom2[i] != '\0') {
        if (nom1[i] != nom2[i]) {
            return false;
        }
        i++;
    }
    return (nom1[i] == '\0' && nom2[i] == '\0');
}

void RecapClient() {
    char nomClient[200];
    printf("Nom du client : ");
    scanf("%s", nomClient);

    bool trouve = false;
    printf("Commandes de %s :\n", nomClient);
    
    for (int i = 0; i < nbCommandes; i++) {
        if (compStr(lesCommandes[i].nom_client, nomClient)) {
            printf("- %d x %s\n", lesCommandes[i].quantite, lesCommandes[i].unProduit.nomP);
            trouve = true ;
        }
    }

    if (trouve==false) {
        printf("Aucune commande trouvée pour %s.\n", nomClient);
    }
}

void TotalAPayer(char nomClient[20]) {
    float total = 0.0;
    bool trouve = false;

    for (int i = 0; i < nbCommandes; i++) {
        if (compStr(lesCommandes[i].nom_client, nomClient)) {
            float prix = lesCommandes[i].unProduit.prixP;
            total += lesCommandes[i].quantite * prix;
            trouve = true;
        }
    }

    if (trouve==true) {
        printf("Total à payer pour %s : %.2f€\n", nomClient, total);
    } else {
        printf("Aucune commande trouvée pour %s.\n", nomClient);
    }
}

void ListeClient(){
    printf ("Liste des clients ayant passé commande : \n");
    for (int i=0 ; i < nbCommandes; i++){
        printf ("- %s \n", lesCommandes[i].nom_client);
    }
}


void exportCommande() {

    FILE *file = fopen("Les_commandes", "w");  
        for (int i = 0; i < nbCommandes; i++) {
            fprintf(file, "%.2f-%d-%d\n", 
                    lesCommandes[i].unProduit.prixP * lesCommandes[i].quantite, 
                    lesCommandes[i].unProduit.calorieP, 
                    lesCommandes[i].quantite);
        }

    fclose(file);
}


int NombreCommande(char NomFichier[20]) {

    FILE *file = fopen(NomFichier, "r"); 
    int nbc = 0;
    char line[100];


    while(!feof(file)){
        nbc++;
        fscanf(file, "%s", line);
        printf("--- %d - %s --\n",nbc,line);

    }


    fclose(file);
    return nbc;
}

void Affiche_Fichier(char NFichier[20]) {

    FILE *file = fopen(NFichier, "r"); 



    float prixTotal;
    int calories, quantite;
    int i = 1;

    while (fscanf(file, "%f-%d-%d\n", &prixTotal, &calories, &quantite) == 3) {
        printf("Commande %d : %.2f€ - %d calories\n", i, prixTotal, calories);
        i++;
    }

    fclose(file);
}

int Calcul_prix(char NFichier[20]) {

    FILE *file = fopen(NFichier, "r"); 
    int nbc = 0;
    char line[3];


    float prix, somme = 0.0;
    int calories, quantite;

    while (fscanf(file, "%f-%d-%d\n", &prix, &calories, &quantite) == 3) {
        somme += prix;
    }

    fclose(file);
    return somme;
}

int Affiche_Moyenne(char NFichier[20]) {

    FILE *file = fopen(NFichier, "r"); 



    float prix, somme = 0.0;
    int nb_calo = 0;
    int calories, quantite;

    while (fscanf(file, "%f-%d-%d\n", &prix, &calories, &quantite) == 3) {
        somme += calories;
        nb_calo++;
    }

    fclose(file);
    return somme/nb_calo;
}

void menu(){
    printf("-----Menu :-----\n");
    printf("1.Afficher la carte\n");
    printf("2.Trouver des produits dans une fourchette de prix\n");
    printf("3.Trouver le produit le moins cher\n");
    printf("4.Trouver le produit le plus calorique\n");
    printf("5.Ajouter un produit\n");
    printf("6.Prendre la commande d'un client\n");
    printf("7.Récapitulatif des commandes d'un client\n");
    printf("8.Total des commandes à payer pour un client\n");
    printf("9.Liste des client ayant passé commande\n");
    printf("10.Stocker les produits dans un fichier\n");
    printf("11.Compter nombre de commande dans un fichier\n");





    int action;
    printf("Que voulais vous faire ?(tapez le numero de l'action)\n");
    scanf(" %d",&action);
    switch (action){
        case 1:
            afficherCarte(); 
            break;
        case 2: {
            float inf, sup;
            printf("Quelle fourchette ?\n Prix inferieur:\n");
            scanf("%f", &inf);
            printf("Prix superieur:\n");
            scanf("%f", &sup);
            produitFourchette(inf, sup);
            break;
        }
        case 3:
            printf("Produit le moins cher : %s\n",Produit_moinsCher().nomP);
            break;
        case 4:
            printf("Produit le plus calorique : %s\n",Produit_plusCalorique().nomP);
            break;
        case 5:
            ajouterProduit();
            break;
        case 6:
            fonctionCommande();
            break;
        case 7:
            RecapClient();
            break;
        case 8: {
            char client[20];
            printf ("Entrer le nom du client :");
            scanf("%s", client);
            TotalAPayer(client);
            break;
        }
        case 9:
            ListeClient();
            break;
        case 10:
            exportCommande();
            break;
        case 11:{
            char NomFichier[20];
            printf ("Entrer le nom du fichier :");
            scanf("%s", NomFichier);
            printf(" %d ",NombreCommande(NomFichier));
            break;
        }
        case 12:{
            char NFichier[20];
            printf ("Entrer le nom du fichier :");
            scanf("%s", NFichier);
            Affiche_Fichier(NFichier);
            break;
        }
        case 13:{
            char NomFichier[20];
            printf ("Entrer le nom du fichier :");
            scanf("%s", NomFichier);
            printf(" %d ",Calcul_prix(NomFichier));
            break;
        }

        default :
            printf("Action introuvable");
    }

}

int main(int argc, char *argv[]){ //programme principal

    menu();
    //prendreCommande();
}







