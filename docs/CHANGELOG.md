# |>HISTORIQUE DE MODIFICATIONS DAGO LIFE V1.0

## Milestone 1

- Ajout des bases du jeu
- Enumération des interfaces utilisateurs (HUD, ACCEUIL, GAME OVER, ...)
- Sauvegarde et chargement de fichier de sauvegarde.
- Mis à jour de README.md

##  Milestone 2

- Correction des erreurs de liaison (linker) en déplaçant les données globales vers data_management.c
- Correction du bug du cycle temporel (minute 0 manquante)
- Correction du "plug" de transition d'état
- Intégration des touches personnalisées pour le mouvement du joueur
- Assainissement des headers pour une meilleure gestion des dépendances
- Ajout du joueur ainsi que ses comportements dans le jeu
- Mis à jour de README.md

## Milestone 3

- [STABLE] Ajout du script d'audit de norme (check_norm.sh)
- [STABLE] Automatisation de l'exportation (make dist)
- [STABLE] Ajout de la cible de lancement (make run)
- Mis à jour de README
- Ajout de Cycle Jour et Nuit [40% done]
- Ajout de logo au demarrage
- Mis à jour Makefile [Ajout de dossier objs/]
- [BUILD] Ajout de l'argument linker rpath ($ORIGIN/lib) pour demander au lanceur Linux de charger les librairies dans le dossier de l'exécutable.
- [BUILD] Modification de la commande `make dist` pour rechercher la librairie libraylib.so du système et l'inclure dans un sous-dossier lib/ au sein de l'archive tar.gz.
- [STABLE] Correction des variables (snake_case) et mise a jour de check_norm.sh.
- [NEW] Ajout de commande (make fix-norm) pour auto-correction.
- [NEW] Creation workflow  pour qu a chaque  git push, GitHub ira compiler votre jeu et vérifier la norme automatiquement !
- [STABLE] Creation des dossiers necessaires pour que le code soit modulable

## Milestone 4

- [FIX] Conservation de la resolution pendant le chargement des ressources.
- [FIX] Securisation des acces au gestionnaire de musique.
- [BUILD] Alignement du workflow de release avec la sortie `dago_life` du Makefile.
- [REFACTOR] Separation des mises a jour UI et du rendu pour missions, inventaire, minimap et boutique.

## Milestone 5

- [NEW] Ajout des entites PNJ (Personnages Non Joueurs / NPC) sous forme de carres colores avec indicateur de direction.
- [NEW] Gestion des deplacements automatiques des PNJ (mandroso, mihemotra, miakatra, midina, mijanona).
- [NEW] Module de gestion de groupe PNJ (NPCManager) avec zones de patrouille et gestion des collisions avec les limites.
