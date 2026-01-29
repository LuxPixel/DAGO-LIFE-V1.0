#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Structure pour un objet
typedef struct {
    int id;
    char nom[50];
    int prix;
    int quantite;
} Objet;

// Structure pour le champion
typedef struct {
    char nom[50];
    int argent;
    Objet* inventaire;
    int nb_objets;
    int capacite_max;
} Champion;

Champion* creer_champion(const char* nom, int argent_initial, int capacite_inventaire) {
    Champion* champion = (Champion*)malloc(sizeof(Champion));
    if (!champion) return NULL;

    strcpy(champion->nom, nom);
    champion->argent = argent_initial;
    champion->nb_objets = 0;
    champion->capacite_max = capacite_inventaire;
    champion->inventaire = (Objet*)malloc(sizeof(Objet) * capacite_inventaire);

    return champion;
}

// Vérifier si le champion peut acheter un objet
bool peut_acheter(Champion* champion, int prix) {
    return champion->argent >= prix;
}

// Acheter un objet
bool acheter_objet(Champion* champion, Objet objet) {
    // Vérifier si le champion a assez d'argent
    if (!peut_acheter(champion, objet.prix)) {
        printf("Pas assez d'argent! Il vous faut %d Ar mais vous n'avez que %d Ar\n",
               objet.prix, champion->argent);
        return false;
    }

    // Vérifier si l'inventaire n'est pas plein
    if (champion->nb_objets >= champion->capacite_max) {
        printf("❌ Inventaire plein!\n");
        return false;
    }

    // Vérifier si l'objet existe déjà dans l'inventaire
    for (int i = 0; i < champion->nb_objets; i++) {
        if (champion->inventaire[i].id == objet.id) {
            champion->inventaire[i].quantite += objet.quantite;
            champion->argent -= objet.prix;
            printf("Acheté %d x %s pour %d Ar \n", objet.quantite, objet.nom, objet.prix);
            printf(" (Argent restant: %d Ar)\n", champion->argent);
            return true;
        }
    }

    // Ajouter le nouvel objet
    champion->inventaire[champion->nb_objets] = objet;
    champion->nb_objets++;
    champion->argent -= objet.prix;

    printf("Acheté %d x %s pour %d Ar (Argent restant: %d Ar)\n",
           objet.quantite, objet.nom, objet.prix, champion->argent);
    return true;
}

// Vendre un objet
bool vendre_objet(Champion* champion, int id_objet, int quantite) {
    for (int i = 0; i < champion->nb_objets; i++) {
        if (champion->inventaire[i].id == id_objet) {
            if (champion->inventaire[i].quantite < quantite) {
                printf("❌ Vous n'avez que %d x %s\n",
                       champion->inventaire[i].quantite, champion->inventaire[i].nom);
                return false;
            }

            int prix_vente = (champion->inventaire[i].prix * quantite) / 2;
            champion->argent += prix_vente;
            champion->inventaire[i].quantite -= quantite;

            printf("✅ Vendu %d x %s pour %d Ar (Argent total: %d Ar)\n",
                   quantite, champion->inventaire[i].nom, prix_vente, champion->argent);

            // Retirer l'objet si quantité = 0
            if (champion->inventaire[i].quantite == 0) {
                for (int j = i; j < champion->nb_objets - 1; j++) {
                    champion->inventaire[j] = champion->inventaire[j + 1];
                }
                champion->nb_objets--;
            }
            return true;
        }
    }

    printf("Objet non trouvé dans l'inventaire\n");
    return false;
}

// Afficher l'inventaire
void afficher_inventaire(Champion* champion) {
    printf("\nINVENTAIRE DE %s \n : " , champion->nom);
    printf("Argent: %d Ar\n", champion->argent);
    printf("Objets (%d/%d):\n", champion->nb_objets, champion->capacite_max);

    if (champion->nb_objets == 0) {
        printf("  (vide)\n");
    } else {
        for (int i = 0; i < champion->nb_objets; i++) {
            printf("  %d. %s x%d (Prix: %d Ar)\n",
                   i + 1,
                   champion->inventaire[i].nom,
                   champion->inventaire[i].quantite,
                   champion->inventaire[i].prix);
        }
    }
}

void detruire_champion(Champion* champion) {
    if (champion) {
        free(champion->inventaire);
        free(champion);
    }
}

// Fonction pour créer un objet facilement
Objet creer_objet(int id, const char* nom, int prix, int quantite) {
    Objet obj;
    obj.id = id;
    strcpy(obj.nom, nom);
    obj.prix = prix;
    obj.quantite = quantite;
    return obj;
}


int main() {
	// Créer un champion avec 100 Ar et capacité de 10 objets
	Champion* hero = creer_champion("Test", 100, 10);

	// Créer quelques objets
	Objet potion = creer_objet(1, "Potion de vie", 30, 1);
	Objet epee = creer_objet(2, "Épée en fer", 80, 1);
	Objet bouclier = creer_objet(3, "Bouclier", 120, 1);
	Objet pain = creer_objet(4, "Pain", 10, 3);

	afficher_inventaire(hero);

	// Tester les achats
	printf("achat d'une potion\n");
	acheter_objet(hero, potion);

	printf("\n achat d'une épée\n");
	acheter_objet(hero, epee);

	printf("\nachat d'un bouclier\n");
	acheter_objet(hero, bouclier);

	afficher_inventaire(hero);

	printf("achat de pain (10 Ar)\n");
	acheter_objet(hero, pain);

	afficher_inventaire(hero);

	printf("Vente de l'épée\n");
	vendre_objet(hero, 2, 1);

	afficher_inventaire(hero);

	printf("Maintenant on peut acheter le bouclier!\n");
	acheter_objet(hero, bouclier);

	afficher_inventaire(hero);
	detruire_champion(hero);

	return 0;
}


