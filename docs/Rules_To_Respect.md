# Les règles d'écriture à respecter

## Ne pas declarer et/ou initialiser les variables dans le GAME LOOP:

<br> Cause : ça alloue des memoires volatilles sur la même adresse et peut être cause des sacaddes dans le jeu.

> Exemple : 10Ko alloué --> on est à 60toursDeBoucles/seconde --> 600Ko/s --> 36Mo/s  

## Ne pas charger les ressources(images, audio, ...) dans le GAME LOOP:

<br> Cause : C'est encore pire que les variables car ce sont de plus en plus grand.  
