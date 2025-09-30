#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct livre {
    char isbn[100];
    char titre[100];
    char auteur[100];
    int annee;
} livre;

typedef struct maillon {
    livre donnees;
    struct maillon* suivant;
} maillon;

void ajouterlivre(maillon** l);
maillon* rechercherlivre(maillon* l, char* isbn);
void supprimerlivre(maillon** l, char* isbn);
void afficherbibliotheque(maillon* l);
void supprimertout(maillon** l);
void mettreajourlivre(maillon* l, char* isbn);

int main() {
    maillon* listelivres = NULL;
    int choix;
    char isbn[100];

    do {
        printf("\n=== menu principal ===\n");
        printf("1. ajouter un livre\n");
        printf("2. rechercher un livre par isbn\n");
        printf("3. supprimer un livre\n");
        printf("4. mettre à jour un livre\n");
        printf("5. afficher tous les livres\n");
        printf("6. quitter\n");
        printf("choisir : ");
        scanf("%d", &choix);
        getchar();

        switch(choix) {
            case 1:
                ajouterlivre(&listelivres);
                break;
            case 2:
                printf("isbn à chercher : ");
                fgets(isbn, 100, stdin);
                isbn[strcspn(isbn, "\n")] = '\0';
                maillon* resultat = rechercherlivre(listelivres, isbn);
                if(resultat != NULL) {
                    printf("titre : %s\n", resultat->donnees.titre);
                } else {
                    printf("aucun livre pour isbn %s\n", isbn);
                }
                break;
            case 3:
                printf("isbn à supprimer : ");
                fgets(isbn, 100, stdin);
                isbn[strcspn(isbn, "\n")] = '\0';
                supprimerlivre(&listelivres, isbn);
                break;
            case 4:
                printf("isbn du livre : ");
                fgets(isbn, 100, stdin);
                isbn[strcspn(isbn, "\n")] = '\0';
                mettreajourlivre(listelivres, isbn);
                break;
            case 5:
                if(listelivres == NULL) {
                    printf("vide\n");
                } else {
                    afficherbibliotheque(listelivres);
                }
                break;
            case 6:
                printf("au revoir!\n");
                supprimertout(&listelivres);
                break;
            default:
                printf("erreur: choix invalide\n");
        }
    } while(choix != 6);

    return 0;
}

// implémentation des fonctions
void ajouterlivre(maillon** l) {
    maillon* nouv = (maillon*)malloc(sizeof(maillon));
    if(nouv == NULL) {
        printf("erreur mémoire!\n");
        exit(1);
    }

    printf("isbn: ");
    fgets(nouv->donnees.isbn, 100, stdin);
    nouv->donnees.isbn[strcspn(nouv->donnees.isbn, "\n")] = '\0';

    printf("titre: ");
    fgets(nouv->donnees.titre, 100, stdin);
    nouv->donnees.titre[strcspn(nouv->donnees.titre, "\n")] = '\0';

    printf("auteur: ");
    fgets(nouv->donnees.auteur, 100, stdin);
    nouv->donnees.auteur[strcspn(nouv->donnees.auteur, "\n")] = '\0';

    printf("année: ");
    scanf("%d", &nouv->donnees.annee);
    getchar();

    nouv->suivant = *l;
    *l = nouv;
    printf("ajout réussi !\n");
}

maillon* rechercherlivre(maillon* l, char* isbn) {
    maillon* courant = l;
    while(courant != NULL) {
        if(strcmp(courant->donnees.isbn, isbn) == 0) {
            return courant;
        }
        courant = courant->suivant;
    }
    return NULL;
}

void supprimerlivre(maillon** l, char* isbn) {
    if(*l == NULL) {
        printf("liste vide !\n");
        return;
    }

    maillon* courant = *l;
    maillon* prec = NULL;

    if(strcmp((*l)->donnees.isbn, isbn) == 0) {
        *l = (*l)->suivant;
        free(courant);
        printf("suppression réussie.\n");
        return;
    }

    prec=*l;
    courant=(*l)->suivant;
    while(courant!=NULL) {
        if(strcmp(courant->donnees.isbn, isbn) == 0) {
            prec->suivant = courant->suivant;
            free(courant);
            printf("suppression réussie.\n");
            return;
        }
        prec=courant;
        courant=courant->suivant;
    }

    printf("isbn introuvable.\n");
}

void afficherbibliotheque(maillon* l) {
    maillon*courant=l;
    while(courant!=NULL) {
        printf("\nisbn: %s\n",courant->donnees.isbn);
        printf("titre: %s\n",courant->donnees.titre);
        printf("auteur: %s\n",courant->donnees.auteur);
        printf("année: %d\n\n",courant->donnees.annee);
        courant=courant->suivant;
    }
}

void supprimertout(maillon** l) {
    maillon* courant=*l;
    while(courant !=NULL) {
        maillon* temp=courant;
        courant=courant->suivant;
        free(temp);
    }
    *l=NULL;
}

void mettreajourlivre(maillon* l, char* isbn) {
    maillon* livre=rechercherlivre(l, isbn);
    if(livre!=NULL) {
        printf("nouveau titre : ");
        fgets(livre->donnees.titre,100,stdin);
        livre->donnees.titre[strcspn(livre->donnees.titre,"\n")] = '\0';
    } else {
        printf("livre pas trouvé.\n");
    }
}
