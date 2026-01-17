#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Article{
    char nom[100];
    float prix;
    float watt;
}T_Article;


T_Article * ajouter_Article(T_Article *tab,int *nb){

    T_Article nouveauA;
    T_Article *newT;

    printf("Saisir nom Article :\n");
    scanf("%s", nouveauA.nom);

    printf("Saisir prix Article :\n");
    scanf("%f", &nouveauA.prix);

    printf("Saisir watt Article :\n");
    scanf("%f", &nouveauA.watt);

    *nb +=1;
    newT = (T_Article *)realloc(tab,(*nb)*sizeof(T_Article));

    if (newT!=NULL){
        tab = newT;
        tab[(*nb)-1] = nouveauA;
    }
    else{
        *nb -=1;
    }

    return tab;


}

void afficherTabArticle(T_Article *tab, int nb){
    for (int i = 0; i < nb; i++){
        printf("l'article : %s ", tab[i].nom);
        printf("-- coute : %f €", tab[i].prix);
        printf("-- et a une puissance de : %f Watt\n", tab[i].watt);
    }
}

void ModifierTabIndice(T_Article *tab, int indice, int nb){

    if (indice >=0 && indice <= nb){
        printf("l'article : %s ", tab[indice].nom);
        printf("-- coute : %f €", tab[indice].prix);
        printf("-- et a une puissance de : %f Watt\n", tab[indice].watt);

        printf("Saisir Un nouveau nom :");
        scanf("%s", tab[indice].nom);

        printf("Saisir le nouveau prix Article :\n");
        scanf("%f", &tab[indice].prix);

        printf("Saisir le nouveau watt Article :\n");
        scanf("%f", &tab[indice].watt);
    }
    else{
        printf("Erreur d'indice Saisi");
    }

}

T_Article * creationArticle(){
    T_Article *nvA;
    char nomArt[100];
    float prixArt;
    float nbWatt;
    nvA = (T_Article*)malloc(sizeof(T_Article));
    printf("nom :");
    scanf("%s",nomArt);
    printf("prix :");
    scanf("%f",&prixArt);
    printf("nbWatt :");
    scanf("%f",&nbWatt);
    strcpy(nvA->nom,nomArt);
    nvA->prix =prixArt;
    nvA->watt = nbWatt;

    return nvA;
}

T_Article * ajouter_unArticle(T_Article *tab, int *nb, T_Article article) {
    T_Article *newT;

    (*nb)++;
    newT = (T_Article *)realloc(tab, (*nb) * sizeof(T_Article));


    tab = newT;
    tab[(*nb)-1] = article;

    return tab;
}



int main(int argc, char const *argv[])
{
    T_Article *tabArticles;
    int nb_articles = 0;
    //Article perceuse = ("perceuse", 55.30, 90);
    nb_articles = 1;

    tabArticles = (T_Article *)malloc(nb_articles*sizeof(T_Article));



    // Option 2 Valable dans tout les cas

    
    strcpy(tabArticles[0].nom,"perceuse");
    tabArticles[0].prix=55.3;
    tabArticles[0].watt=90;

    //ajouter_Article(tabArticles,&nb_articles);
    //ModifierTabIndice(tabArticles,0,nb_articles);
    creationArticle();
    afficherTabArticle(tabArticles,nb_articles);
    



    return 0;
}

