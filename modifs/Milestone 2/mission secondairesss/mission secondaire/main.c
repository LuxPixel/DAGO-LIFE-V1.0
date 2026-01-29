#include <stdio.h>
#include <string.h>

typedef struct {
    char nom[20];
    int prix;
    int quantite;
} Objet;

typedef struct {
    int argent;
    Objet inventaire[4];
} Joueur;

void afficherInventaire(Joueur *j);
void acheter(Joueur *j, int index);
void vendre(Joueur *j, int index);
void miniJeu(Joueur *j);
void logiqueQuete(Joueur *j);

int main() {
    Joueur joueur = {3000, {{"Vary", 500, 0}, {"Hena", 700, 0}, {"Finday", 1000, 0}, {"Legume", 400, 0}}};
    int choix, item;

    while (1) {
        printf("\n--- MENU ---\n");
        printf("1. Acheter\n2. Vendre\n3. Mini-jeu\n4. Inventaire\n5. Quete\n0. Quitter\nChoix : ");
        scanf("%d", &choix);

        switch (choix) {
            case 1:
                printf("Que veux-tu acheter ? (0=Vary, 1=Hena, 2=Finday, 3=Legume) : ");
                scanf("%d", &item);
                acheter(&joueur, item);
                break;
            case 2:
                printf("Que veux-tu vendre ? (0=Vary, 1=Hena, 2=Finday, 3=Legume) : ");
                scanf("%d", &item);
                vendre(&joueur, item);
                break;
            case 3:
                miniJeu(&joueur);
                break;
            case 4:
                afficherInventaire(&joueur);
                break;
            case 5:
                logiqueQuete(&joueur);
                break;
            case 0:
                printf(" Fin du jeu.\n");
                return 0;
            default:
                printf("Choix invalide.\n");
        }
    }
}

// === Fonctions séparées ===
void afficherInventaire(Joueur *j) {
    printf("\n--- Inventaire ---\n");
    for (int i = 0; i < 4; i++)
        printf("%s : %d unité(s)\n", j->inventaire[i].nom, j->inventaire[i].quantite);
    printf("Argent : %d Ar\n", j->argent);
}

void acheter(Joueur *j, int index) {
    if (index < 0 || index > 3) return;
    Objet *obj = &j->inventaire[index];
    if (j->argent >= obj->prix) {
        j->argent -= obj->prix;
        obj->quantite++;
        printf(" Achat réussi : %s (+1)\n", obj->nom);
    } else {
        printf(" Pas assez d’argent.\n");
    }
}

void vendre(Joueur *j, int index) {
    if (index < 0 || index > 3) return;
    Objet *obj = &j->inventaire[index];
    if (obj->quantite > 0) {
        j->argent += obj->prix / 2;
        obj->quantite--;
        printf(" Vente réussie : %s (-1)\n", obj->nom);
    } else {
        printf(" Tu n’as plus de %s.\n", obj->nom);
    }
}

void miniJeu(Joueur *j) {
    int score;
    printf("\n MINI-JEU : Tape ton score (0–100000) : ");
    scanf("%d", &score);
    if (score >= 50000) {
        printf(" Bravo ! Tu gagnes 500 Ar !\n");
        j->argent += 500;
    } else {
        printf(" Trop bas, réessaie.\n");
    }
}

void logiqueQuete(Joueur *j) {
    int vary = j->inventaire[0].quantite;
    int hena = j->inventaire[1].quantite;
    if (vary >= 3 && hena >= 1) {
        printf(" Quete accomplie ! +1000 Ar.\n");
        j->argent += 1000;
    } else {
        printf(" Objectif : 3 vary et 1 hena.\n");
    }
}
