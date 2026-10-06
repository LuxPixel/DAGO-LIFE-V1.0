# Revue technique du projet DAGO LIFE

Date: 18-06-2026

Ce rapport couvre l'etat actuel du projet apres analyse statique du code, compilation
complete et verification de la norme. La camera a ete verifiee par lecture du flux
`main -> UpdateGameScreen -> DrawGameScreen` et des coordonnees utilisees par les
objets de scene. Aucun test visuel interactif n'a ete execute dans une fenetre de jeu.

## Resume executif

Le projet est un prototype jouable en C avec raylib. La structure globale est saine:
les sources sont separees entre `core`, `entities`, `ui` et `utils`, les assets sont
centralises, et le Makefile compile avec `-Wall -Wextra -Werror`.

Les modules principaux existent deja: intro, menu principal, ecran de jeu, game over,
joueur, cycle jour/nuit, meteo, inventaire, missions, boutique, minimap et settings.
Le niveau de finition est toutefois encore celui d'un prototype: plusieurs systemes
affichent une interface mais n'ont pas encore toute leur logique de gameplay.

Les controles effectues passent:

```bash
make -B
make norm
```

## Verification camera et scene

### Ce qui est coherent

- La camera suit bien le joueur dans l'ecran de jeu: `res.camera.target` est mis sur
  `game_screen.player.position` avant `UpdateGameScreen`.
- L'offset de camera est mis au centre de l'ecran, donc le joueur reste visuellement
  centre tant que la camera suit sa position.
- Le joueur et la route sont dessines dans le meme repere monde, entre `BeginMode2D`
  et `EndMode2D`.
- Le ciel, le soleil, la meteo et les UI sont dessines hors camera. C'est coherent
  pour des overlays ecran: HUD, pluie, missions, inventaire, minimap.
- La correction recente de `LoadResources` conserve maintenant `res.screen`, ce qui
  evite d'initialiser le joueur, la minimap et le soleil avec une taille `0x0`.

### Points incoherents ou fragiles

- La route utilise des dimensions derivees de l'ecran (`screen.height * 0.3f` et
  `screen.height * 0.75f`) alors qu'elle est dessinee dans le repere monde. Tant que
  la camera a un zoom fixe a `1.0f`, le rendu reste acceptable, mais le systeme
  melange coordonnees monde et coordonnees ecran.
- Le joueur est initialise a `screen_height * 0.75`, et la route a aussi son sol a
  `screen.height * 0.75`. Cela aligne le joueur avec la route au demarrage, mais ce
  n'est pas une vraie constante de monde. Une resolution ou un resize peut changer le
  sol logique du niveau.
- La minimap calcule `ratio = player_x / screen_w`. Cela marche seulement si la
  largeur du monde est implicitement egale a la largeur ecran. Avec une route longue
  ou infinie, la position du marqueur n'a pas de sens stable.
- Le road tiling depend de `road.width`. Si la texture ne charge pas et que
  `road.width == 0`, le calcul `player_x / road.width` devient dangereux.
- Les effets meteo sont dessines hors camera. C'est correct pour une meteo ecran,
  mais pas pour des effets attaches au monde comme une fumee sortant d'un objet fixe.
  Aujourd'hui `smoke_origin` est lie a l'ecran, pas a une position de decor.

### Recommandation camera

Definir un vrai repere monde pour le gameplay:

- `WORLD_GROUND_Y`, `WORLD_LEFT_LIMIT`, `WORLD_RIGHT_LIMIT` ou un systeme de chunks.
- Positionner le joueur, la route, les NPC et les objets en coordonnees monde.
- Garder le ciel, la pluie, le HUD, les menus et la minimap en coordonnees ecran.
- Donner a la minimap une largeur de monde explicite au lieu de `screen_w`.
- Ajouter une fonction dediee `UpdateCamera(Res *res, const Player *player)` pour
  centraliser le suivi, le zoom et les futures limites de camera.

## Revue globale du code

### Architecture

Points forts:

- Decoupage clair des dossiers.
- Prototypes centralises dans `includes/dlf.h`.
- Makefile simple et lisible.
- Les fonctions principales du jeu sont courtes dans l'ensemble.

Risques:

- `dlf.h` inclut presque tous les headers, et certains headers incluent `dlf.h`.
  Cela cree une dependance globale difficile a maintenir.
- `gestion.c`, `compile`, `dago_life`, `objs/` et des assets de travail semblent etre
  des artefacts historiques ou generes. Ils polluent la racine et peuvent creer de la
  confusion.
- Les structures publiques contiennent beaucoup de details internes. A terme, il
  faudra reduire la surface publique.

### Gameplay

Points forts:

- Le joueur, l'inventaire, les missions, la boutique et la minimap existent deja.
- Les touches configurables sont utilisees dans les modules principaux.
- Le cycle jour/nuit donne une base visuelle utile.

Risques:

- La boutique ne fait pas encore d'achat ou de vente: les branches `PANEL_BUY` et
  `PANEL_SELL` sont des placeholders.
- Les missions sont incompletes: la mission explorateur n'a pas de progression, et
  certaines conditions sont tres approximatives.
- La sauvegarde ne persiste que `life` et `money`. L'inventaire, missions, position
  joueur et settings avances ne sont pas sauvegardes.
- Il n'y a pas encore de collisions, de limites de monde, de NPC, de dialogue ou
  d'interactions scene solides.

### Ressources et audio

Points forts:

- Les assets sont bien regroupes dans `assets/`.
- Le chargement audio est maintenant protege contre un `MusicManager` nul.

Risques:

- `LoadTextureFromFile` ne verifie pas si `LoadImage` a reussi avant de creer la
  texture.
- Plusieurs `UnloadTexture` ou `UnloadSound` supposent que la ressource existe.
- `InitShopPanel` ne verifie pas les retours de `NewPanelBtn` avant de chainer les
  `next`, ce qui peut crasher en cas d'echec malloc.
- Les musiques chargees avec `LoadMusicStream` ne sont pas verifiees individuellement.

### UI

Points forts:

- Les UI principales existent et sont utilisables.
- Une partie du rendu a ete rendue plus propre avec des pointeurs `const`.

Risques:

- `settings_ui.c` est gros, dense et duplique les rectangles entre update et draw.
- Plusieurs UI utilisent des positions fixes qui peuvent mal tenir sur petits ecrans.
- Le menu game over utilise des positions de boutons fixes, non adaptees a la
  resolution courante.
- Certains textes peuvent depasser ou se chevaucher selon la resolution et la langue.

### Donnees et persistance

Points forts:

- Il existe une sauvegarde minimale et une configuration persistante.

Risques:

- Les fichiers `save.dlf` et `settings.cfg` sont binaires sans version de format.
- Les `fread` ne sont pas valides completement. Un fichier partiel peut laisser des
  valeurs invalides.
- `resolution_id`, `volume` et les key bindings ne sont pas clamps apres chargement.
- Un fichier corrompu peut provoquer une resolution hors tableau ou des touches
  invalides.

### Build, CI et norme

Points forts:

- `make -B` compile actuellement.
- `make norm` passe apres corrections.
- Le workflow de release pointe maintenant vers `dago_life`, la sortie reelle du
  Makefile.

Risques:

- Deux workflows GitHub font des builds similaires, avec des approches raylib
  differentes. Cela augmente la maintenance.
- `make dist` cree `release/` avec `mkdir release/` sans `-p`; une release deja
  presente fera echouer la cible.
- `.gitignore` ignore `objs/` et `dago_life`, mais des artefacts semblent deja suivis
  ou presents dans le depot.

### Qualite et tests

Points forts:

- Les warnings C sont traites comme erreurs.
- La norme locale existe et est lancee par Makefile.

Risques:

- Il n'y a pas encore de tests unitaires automatises.
- Les modules dependants de raylib sont difficiles a tester car ils lisent directement
  `GetScreenWidth`, `GetFrameTime`, `IsKeyPressed`, etc.
- La norme est basee sur des `grep`; elle peut produire des faux positifs et ne
  remplace pas un formatteur ou un analyseur C.

## Taches a faire par ordre d'importance

### P0 - Stabilite et crashes potentiels

1. Ajouter une verification de chargement dans `LoadTextureFromFile` et proteger les
   appels qui utilisent `road.width`, `texture.id`, `sound.frameCount`, etc.
2. Proteger `InitShopPanel` contre les echecs de `malloc` sur chaque bouton.
3. Valider les valeurs chargees depuis `settings.cfg`: `resolution_id`, `volume` et
   touches.
4. Valider les lectures de `save.dlf` et remettre des defaults si le fichier est
   incomplet ou corrompu.
5. Eviter `UnloadFont(GetFontDefault())` si la police custom n'a pas ete chargee.

### P1 - Camera, monde et coherence scene

1. Introduire des constantes monde: sol, largeur de monde, limites, echelle.
2. Remplacer la dependance de la route a `screen.height` par des coordonnees monde.
3. Centraliser la camera dans une fonction `UpdateCamera`.
4. Ajouter des limites ou un comportement de camera pour les bords du monde.
5. Corriger la minimap pour utiliser une largeur de monde, pas `screen_w`.
6. Decider si la fumee est un effet ecran ou un effet monde, puis la placer dans le
   bon repere.

### P2 - Gameplay essentiel

1. Implementer les actions achat/vente de la boutique.
2. Relier les missions aux vraies actions joueur.
3. Sauvegarder l'inventaire, les missions completees et la position du joueur.
4. Ajouter des collisions simples et des zones interactives.
5. Remplacer le rectangle joueur par le spritesheet deja present dans les assets.

### P3 - Architecture et maintenabilite

1. Reduire les dependances circulaires entre headers.
2. Decouper `settings_ui.c` en petites fonctions de layout, update et draw.
3. Separrer les API publiques des details internes de modules.
4. Retirer ou archiver `gestion.c`, `compile` et les anciens assets de travail si
   ce sont des fichiers historiques.
5. Unifier les workflows GitHub pour avoir une seule source de verite CI.

### P4 - Tests et outillage

1. Ajouter des tests unitaires C pour inventaire, settings, save/load et missions.
2. Ajouter une cible `make test`.
3. Ajouter un test de build propre en CI: `make clean && make && make norm`.
4. Ajouter une verification des assets requis au lancement.
5. Remplacer progressivement les controles `grep` de norme par un outil plus robuste
   ou documenter clairement leurs limites.

### P5 - UI et experience joueur

1. Adapter le game over, settings et menus aux resolutions supportees.
2. Harmoniser les styles UI et les tailles de texte.
3. Ajouter des feedbacks clairs pour achat, vente, mission completee et sauvegarde.
4. Ajouter un ecran/panel de pause distinct du game over.
5. Ajouter des etats vides propres pour inventaire, boutique et missions.

## Conclusion

La base est correcte pour continuer le developpement. La priorite technique doit etre
la stabilite des ressources, la definition d'un vrai repere monde et la finalisation
des boucles de gameplay deja visibles. La camera suit le joueur, mais elle s'appuie
encore sur des coordonnees derivees de l'ecran; c'est coherent pour le prototype,
mais fragile pour une carte plus grande, du zoom, des collisions ou des scenes riches.
