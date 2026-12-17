# Snake en terminal 
# Pierre CASIER - IMAC3

Projet de jeu du Snake en C++ dans le terminal.

#1. Execution
Pour mon jeu snake, il n'y a pas d'exécution particulière.

Une fois le jeu lancé, trois menus s'enchaînent :
1. le choix des touches (ZQSD, WASD ou les flèches) ;
2. le choix de la taille du plateau (petit 15x15, moyen 20x20, grand 30x20) ;
3. le choix du niveau (1, 2 ou 3).

## 2. Organisation 

### Les fichiers

- "src/Position.hpp" : la structure "Position" ("x" = colonne, "y" = ligne)
- "src/Snake.hpp" et "src/Snake.cpp" : la structure "Snake" ("body", "direction", "score") et les fonctions associées : "creer_snake", "proch_tete", "change_direction", "avancer" et "mordre".
- "src/main.cpp" : le plateau, la nourriture, l'affichage, les menus et la boucle de jeu.
- "CMakeLists.txt".

### Les choix d'implémentation

- **Le plateau** est une structure "Plateau" dans "main.cpp" avec "width", "height", le niveau "niv". Une fonction "mur()" qui détermine quelle case sont des murs. Les murs peuvent être adapté pour les différents niveaux.
  
- **Le corps du serpent** est un "std::vector<Position>". La logique est classique avance = ajout d'une case devant et si le serpent ne grandit pas (mange pas) alors on supprime la case de derrière.
  
- **La nourriture** ("spawn_food") tire une case au hasard, refait son tirage si ça tombe sur un mur ou une case du snake.
  
- **L'affichage** ("draw") qui vient dessiner le plateau.
  
- **La boucle de jeu** qui lance le déroulement du jeu
  
- **Les collisions** : on regarde le mur ou le snake avant de le déplacer

## 3. Améliorations

### Touches personnalisables
Le joueur peut choisir ses touches de clavier entre ZQSD, WASD et les flèches. En fonction de son choix ses touches pour déplacer son snake seront modifiées.

### Niveaux
Après le choix de la taille, le joueur choisit son niveau :
- **Niveau 1** : plateau vide (juste mur).
- **Niveau 2** : deux murs placés au milieu du plateau. C'est un niveau très simple qui m'a servi de test pour voir et que j'ai décidé de garder dans le code final.
- **Niveau 3** : j'ai ajouté deux barres horizontales, une dans la partie haute et une dans la partie basse du plateau. 

### Tout petit petit +
À la fin de la partie, un message différent s'affiche selon le score (0, plus de 5, ou entre les deux).

## 4. Bilan : problèmes rencontrés et solutions

## 4. Bilan : problèmes rencontrés et solutions

**Comprendre les struct et les fichiers .cpp / .hpp.** Au début, je ne comprenais pas comment fonctionnaient les struct et les fichiers cpp et hpp. Je ne voyais pas bien comment les faire fonctionner ensemble. J'ai donc commencé par faire un squelette de snake, qui n'était pas entièrement fonctionnel mais qui avait les logiques principales de plateau, nourriture et déplacement. Ce squelette, je l'ai fait uniquement dans le main avec des variables globales ("void jeu()", "void logic()"...). Rester simple au départ uniquement sur le main avec ce pseudo code de test de logique de jeu m'a été assez utile par la suite. DE un pour comprendre le jeu tout simplement et ensuite pour comprendre le fonctionnement du plateau et du snake. (même si j'ai dû quand même modifier le code après, j'avais une bonne petite base pour commencer mon travail).

**Passer à la version structurée.** Ensuite, j'ai pu relire le cours et discuter avec mon camarade Romain, qui a pu m'expliquer un peu le fonctionnement des fichiers et des struct. Avec ces explications, j'ai pu suivre l'énoncé. J'ai donc créé "main.cpp", "Position.hpp", "Snake.cpp" et "Snake.hpp".

**Le déplacement du serpent.** J'ai eu des difficultés pour réussir à faire avancer le snake, et notamment la logique : s'il ne grandit pas, je fais disparaître la fin de son corps. Je ne connaissais pas la fonction "pop_back", je suis donc allé me renseigner sur des forums en ligne pour voir ce qui était possible de faire et comment le faire. Je préfère les forums car je trouve que la doc officiel est part moment difficile à lire et à comprendre.

**Le plateau.** J'ai décidé de créer mon plateau dans le main. Ce plateau est d'ailleurs largement issu de mon premier pseudo snake, ce qui m'a été très pratique. Cela m'a permis de faire un vrai gain de temps et de reflexion. 

**Réutiliser les fonctions des autres fichiers.** Pour ce qui est des difficultés du main, la logique du menu était assez simple, de même pour l'utilisation des touches, même si au départ j'ai eu du mal avec l'écriture et j'ai fait pas mal d'erreurs. Mais la vraie difficulté que j'ai rencontrée a été la réutilisation des fonctions créées dans les autres fichiers cpp. Je n'avais pas du tout le réflexe de reprendre les fonctions écrites, et j'ai même oublié à quelques reprises comment elles fonctionnaient avec des oublis de paramètre ou autres. Ce n'était vraiment pas évident. La jonction entre les fichiers, avec des appels à droite et à gauche ne m'est pas du tout venu naturellement... 

**Un faux bug dans les niveaux.** Au départ, j'avais mis le choix du niveau en premier, et cela a créé des problèmes car les dimensions des barres de murs ne correspondaient plus à la taille du plateau choisie. Je croyais que c'était un bug dans mon code et j'ai essayé de le corriger, sans succès. Au final, le tout c'est résolu assez facilement car il suffisait que je mette la demande de niveau après avoir choisi la taille du plateau. C'était donc juste déplacer le choix.

**Ce que je n'ai pas fait.** Je n'ai pas souhaité faire l'interface graphique ou d'autres améliorations car je n'ai tout simplement pas réussi, et j'avais peur de casser mon code.