#include<stdio.h> //printf et scanf
#include<stdlib.h> 

#include<string.h> //strcpy
#include<stdbool.h>

//Declaration des variables -- Ex1

struct Noeud{
    float val;
	struct Noeud *next;
};


struct Noeud *nouveauNoeud(){
    struct Noeud *nouveau = (struct Noeud *)malloc(sizeof(struct Noeud));
    float val;
    printf("Saisir la valeur");
    scanf("%f", &val);
    nouveau-> val= val;
    nouveau->next = NULL;
    return nouveau;
}


struct Noeud *nouveauNoeudVal(float val){
    struct Noeud *nouveau = malloc(sizeof(struct Noeud));
    nouveau->val = val;
    nouveau->next = NULL;
    return nouveau;  
}

void afficherNoeud(struct Noeud *unNoeud){
    if (unNoeud!=NULL){
        printf("%f \n", unNoeud->val);
    }
    else{
        printf("Nul");
    }
}

struct Noeud * InsererEnDébut(struct Noeud *unNoeud, struct Noeud *lst){
    unNoeud->next=lst;
    return unNoeud;
}

void afficherLst(struct Noeud * lst){
    struct Noeud * enCours;
    enCours =lst;
    while(enCours != NULL){
        printf("%f \n", enCours->val);
        enCours = enCours->next;
    }
}

int countLst(struct Noeud * lst){
    struct Noeud * enCours;
    int cpt = 0;
    enCours =lst;
    while(enCours != NULL){
        cpt++;
        enCours = enCours->next;
    }
    return cpt;
}

struct Noeud * getNoeud(int i, struct Noeud *lst){
    struct Noeud * enCours;
    int cpt = 0;
    enCours=lst;
    while (enCours != NULL && cpt != i){
        enCours = enCours->next;
        cpt++;
    }
    if (enCours == NULL){
        return NULL;
    }
    return enCours;
}


struct Noeud * getNoeudrec(int i, struct Noeud *lst){
    if (lst == NULL) {
        return NULL;
    }
    if (i == 0) {
        return lst;
    }
    return getNoeudrec(i - 1, lst->next);
}




struct Noeud * InsererEnFin(struct Noeud *unNoeud, struct Noeud *lst){
    if (lst == NULL) {
        return unNoeud;
    }

    struct Noeud *enCours = lst;
    while (enCours->next != NULL) {
        enCours = enCours->next;
    }
    enCours->next = unNoeud;
    return lst;
}


int main(int argc, char const *argv[])
{   
    
    struct Noeud * unNoeud = nouveauNoeud();
    struct Noeud * unAutreNoeud =nouveauNoeudVal(7);
    struct Noeud * n2 =nouveauNoeudVal(9);
    struct Noeud * n1 =nouveauNoeudVal(3);
    afficherNoeud(unNoeud);
    afficherNoeud(unAutreNoeud);

    //EX 2.1
    struct Noeud * lst = NULL;
    //EX 2.2
    lst = InsererEnDébut(n1,lst);
    lst = InsererEnDébut(unAutreNoeud,lst);

    //EX 3.3
    afficherLst(lst);

    //EX 3.4
    printf("%d \n",countLst(lst));

    // EX 3.5
    if (getNoeud(2,lst)!= NULL){
        printf("%f",getNoeud(2,lst)->val);
    }
    //Ex 4.1
    printf("Affichage nouvelle liste\n");
    lst = InsererEnFin(n2,lst);
    afficherLst(lst);

    printf("Test\n");
    afficherNoeud(getNoeud(0,lst));
    afficherNoeud(getNoeudrec(0,lst));
    
    return 0;
}





