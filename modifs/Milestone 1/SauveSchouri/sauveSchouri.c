#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define CLE 0xAA

typedef struct {
    float x;
    float y;
    int score;
    int niveau;
} Joueur;

int gererFichier(const char *nom, Joueur *j, int ecrire) {
    FILE *f = fopen(nom, ecrire ? "wb" : "rb");
    if (!f) return 0;

    unsigned char *ptr = (unsigned char *)j;
    for (size_t i = 0; i < sizeof(Joueur); i++) {
        unsigned char octet;
        if (ecrire) octet = ptr[i] ^ CLE;
        else {
            if (fread(&octet, 1, 1, f) != 1) break;
            octet ^= CLE;
        }
        ptr[i] = octet;
        if (ecrire) fwrite(&octet, 1, 1, f);
    }

    fclose(f);
    return 1;
}

void afficherJoueur(Joueur j) {
    printf("Position: (%.2f, %.2f)\nScore: %d | Niveau: %d\n", j.x, j.y, j.score, j.niveau);
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    Joueur joueur = {0};
    int choix;

    while (1) {
        printf("\n--- MENU ---\n1. Modifier\n2. Sauvegarder\n3. Charger\n4. Afficher\n0. Quitter\nChoix: ");
        if (scanf("%d", &choix) != 1) { while(getchar()!='\n'); printf("Choix invalide.\n"); continue; }

        switch (choix) {
            case 1:
                printf("X: "); scanf("%f", &joueur.x);
                printf("Y: "); scanf("%f", &joueur.y);
                printf("Score: "); scanf("%d", &joueur.score);
                printf("Niveau: "); scanf("%d", &joueur.niveau);
                break;
            case 2:
                gererFichier("save.dlf", &joueur, 1) ? printf("Sauvegarde réussie\n") : printf("Erreur\n");
                break;
            case 3:
                gererFichier("save.dlf", &joueur, 0) ? printf("Chargement réussi\n") : printf("Aucun fichier\n");
                break;
            case 4:
                afficherJoueur(joueur);
                break;
            case 0:
                printf("Au revoir !\n");
                return 0;
            default:
                printf("Choix invalide.\n");
        }
    }

    return 0;
}
