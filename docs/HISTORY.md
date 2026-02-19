# HISTORY.md

## [19-02-2026]

- **Nettoyage des Headers** : Le code ne compilait plus à cause de la variable `resolutions` définie plusieurs fois. J'ai déplacé la définition dans `data_management.c` et rajouté les bibliothèques manquantes dans les `.h` pour que tout soit propre.
- **Correction du Temps** : Le jeu sautait la minute 00 à chaque heure (on passait de 59 à 01 directement). C'est corrigé dans `timecycle.c`.
- **Sync du Joueur** : Le joueur se téléportait bizarrement après l'introduction. Maintenant sa position est bien transmise entre l'intro et le début du jeu dans `main.c`.
- **Touches Persos** : Le joueur utilisait toujours les flèches du clavier même si on changeait les touches dans les paramètres. Maintenant, il utilise bien les touches choisies dans le fichier de config.
