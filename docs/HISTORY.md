# HISTORY.md

## [19-02-2026]

- **Nettoyage des Headers** : Le code ne compilait plus à cause de la variable `resolutions` définie plusieurs fois. J'ai déplacé la définition dans `data_management.c` et rajouté les bibliothèques manquantes dans les `.h` pour que tout soit propre.
- **Correction du Temps** : Le jeu sautait la minute 00 à chaque heure (on passait de 59 à 01 directement). C'est corrigé dans `timecycle.c`.
- **Sync du Joueur** : position bien transmise entre l'intro et le début du jeu dans `main.c`.
- **Touches Persos** : Le joueur utilisait toujours les flèches du clavier même si on changeait les touches dans les paramètres. Maintenant, il utilise bien les touches choisies dans le fichier de config.
- **Automatisation** : Ajout de `scripts/check_norm.sh` pour vérifier les noms de variables et fonctions automatiquement. Ajout de `make dist` pour créer des archives de partage rapidement.

## [18-06-2026]

- **Initialisation des ressources** : `LoadResources` effacait `res.screen` apres l'ouverture de la fenetre. La resolution est maintenant conservee avant la remise a zero de la structure.
- **Audio** : les appels au `MusicManager` sont maintenant proteges pour eviter un crash quand le peripherique audio ou l'allocation echoue.
- **Workflow GitHub** : le workflow de release cherchait `build/dago_life` alors que le Makefile genere `dago_life` a la racine.
- **UI** : les fonctions de rendu ne gerent plus les toggles clavier pour les missions, et les rendus UI acceptent des donnees constantes quand ils ne les modifient pas.

## [16-09-2026]

- **Système de PNJ (Personnages Non Joueurs)** : Ajout d'une gestion complète d'entités PNJ autonomes dans `npc.h` et `npc.c`.
- **Déplacement automatique** : Les PNJ se déplacent aléatoirement dans les 4 directions (*mandroso* / droite, *mihemotra* / gauche, *miakatra* / haut, *midina* / bas) avec pauses (*mijanona*) et détection des limites de zone.
- **Rendu visuel** : Affichage sous forme de carrés de couleurs variées avec un indicateur visuel d'orientation (yeux / regard).
- **Intégration moteur** : Initialisation, mise à jour et rendu intégrés dans `game_screen.c` et ajout au `Makefile`.
