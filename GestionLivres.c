#include<stdio.h>
#include<stdlib.h>
#include<string.h>

//  Le programme demande les informations suivantes pour chaque livre : titre,
//  auteur, prix et quantite en stock. Les informations sont stockees dans des
//  tableaux distincts. 

typedef struct{
    char *titre;
    char *auteur;
    double prix;
    int quantite;
}Livre;

// Ajouter un Livre au Stock
void AjouterLivre(Livre *v){
    int t,a;
    printf("Entrez le nombre des caracteres de titre de livre:");
    scanf("%d",&t);
    printf("Entrez le nombre des caracteres d'auteur de livre:");
    scanf("%d",&a);
    v->titre=malloc((t+1)*sizeof(char));
    v->auteur=malloc((a+1)*sizeof(char));
    printf("Entrez le titre du livre:");
    scanf("%s",v->titre);
    printf("Entrez l'auteur du livre:");
    scanf("%s",v->auteur);
    printf("Entrez le prix du livre:");
    scanf("%lf",&v->prix);
    printf("Entrez le quantite du livre:");
    scanf("%d",&v->quantite);
}

void Ajouter(Livre *v, int n){
    int i;
    for(i=0;i<n;i++){
        printf("\n Ajouter le %d Livre:\n",i+1);
        AjouterLivre(&v[i]);
    }
}

// Afficher Tous les Livres Disponibles
void AfficherLivre(Livre *v){
    printf("\n Titre: %s",v->titre);
    printf("\n Auteur: %s",v->auteur);
    printf("\n Prix: %.2lf",v->prix);
    printf("\n Quantite: %d",v->quantite);
}

void Afficher(Livre *v, int n){
    int i;
    for(i=0;i<n;i++){
        if(v[i].quantite>0){
            printf("\nLes Informations du livre %d est: ",i+1);
            AfficherLivre(&v[i]);
        }
    }
}

//Rechercher un livre par son titre
int RechercheLivre(Livre *v, int n, char *t, int *j){
    int i;
    for(i=0;i<n;i++){
        if(strcmp(v[i].titre,t)==0){
            *j=i;
            return 1;
        }
    }
    return 0;
}

void Rechercher(Livre *v, int n, char *t){
    int i;
    if(RechercheLivre(v,n,t,&i)==1){
        printf("\nLivre trouve :\n");
        AfficherLivre(&v[i]);
    }
    else{
        printf("\nLe livre n'existe pas!!!");
    }
}

//Mettre a jour la quantite d'un livre
void MiseAJour(Livre *v, int n, char *t){
    int i;
    if(RechercheLivre(v,n,t,&i)==1){
        printf("\n Entrez la nouvelle quantite svp:");
        scanf("%d",&v[i].quantite);
    }
    else{
        printf("\nLe livre n'existe pas!!!");
    }
}

//Supprimer un livre du stock
void supprimer(Livre *v, int *n, char *t){
    int indice,i;
    if(RechercheLivre(v,*n,t,&indice)==1){
        for (i=indice;i<*n-1;i++){
            v[i] = v[i + 1];
        }
        (*n)--;
        printf("\nLivre est supprime\n");
    }else{
        printf("\nLe livre n'existe pas !!!\n");
    }
}

//Afficher le nombre total de livres en stock
void AfficheQ(Livre *v, int n){
    int cpt=0;
    int i;
    for(i=0;i<n;i++){
        cpt+=v[i].quantite;
    }
    printf("\n nombre totale de quantite est : %d",cpt);
}

int main(){
    Livre *l;
    char *d;
    int n,i;
    int m;
    /**********Ajout***********/
    printf("Entrez le nombre des livres a ajouter: ");
    scanf("%d",&n);
    l=malloc(n*sizeof(Livre));
    Ajouter(l,n);
    Afficher(l,n);
    /**********Recherche************/
    printf("\nEntrez nombre des caracteres du titre a rechercher: ");
    scanf("%d",&m);
    d=malloc((m+1)*sizeof(char));
    printf("Entrez le titre du livre a recherche:");
    scanf("%s",d);
    Rechercher(l,n,d);
    /**********Mise A Jour************/
    printf("\nEntrez le titre du livre a mettre a jour: ");
    scanf("%s",d);
    MiseAJour(l,n,d);
    Afficher(l,n);
    /*********Supprime*************/
    printf("\nEntrez le titre du livre a supprimer: ");
    scanf("%s",d);
    supprimer(l,&n,d);
    Afficher(l,n);
    /********Nombre Totale De Quantite**************/
    AfficheQ(l,n);
    /********Free De Memoire***************/
    free(d);
    free(l);
    return 0;
}