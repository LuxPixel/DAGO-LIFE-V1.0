#include <stdio.h>
#include <unistd.h>
#define sleep(x) sleep(1000 * (x))

void afficherEvenement(int heure);
void avancerHeure(int *heure, int *jour);

int main() {
    int heure = 6;
    int jour = 1;

    while (jour <= 3) {
        printf("\n=== ANDRO %d - %02dh ===\n", jour, heure);
        afficherEvenement(heure);
        sleep(1);
        avancerHeure(&heure, &jour);
    }

    printf("\nFarany ny fihodinana ny fotoana.\n");
    return 0;
}

void afficherEvenement(int heure) {
    if (heure >= 6 && heure <= 11)
        printf("Masoandro, fotoana hiasa.\n");
    else if (heure >= 12 && heure <= 14)
        printf("Atoandro, fotoana hihinana.\n");
    else if (heure >= 15 && heure <= 17)
        printf("Mikarakara ny faran'ny andro.\n");
    else if (heure >= 18 && heure <= 21)
        printf("Alina, fotoana hiala sasatra.\n");
    else
        printf("Alina, fotoana hatory.\n");

    // Evenements speciaux
    switch (heure) {
        case 12: printf("Atoandro izao, misakafo tsara.\n"); break;
        case 18: printf("Mody ny masoandro, manomana hatory.\n"); break;
        case 22: printf("Reraka ianao, tokony hatory.\n"); break;
    }
}

void avancerHeure(int *heure, int *jour) {
    (*heure)++;
    if (*heure >= 24) {
        *heure = 0;
        (*jour)++;
        printf("\nManomboka andro vaovao...\n");
    }
}
