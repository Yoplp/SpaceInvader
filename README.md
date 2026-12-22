# Space Invaders en sous-systèmes

Un Space Invaders en C++17 avec [Raylib](https://www.raylib.com/), découpé en sous-systèmes sur le modèle d'Unreal Engine. Travaux pratiques 1 et 2 du séminaire en jeu vidéo de l'UQAC, automne 2026.

![Le jeu avec le panneau F1 ouvert, à côté de l'arborescence du code](docs/capture.png)

## Lancer le jeu

Il faut CMake 3.14 ou plus et un compilateur C++17. Raylib 5.0 est téléchargé pendant la configuration.

```sh
cmake -B build
cmake --build build
```

L'exécutable `SpaceInvaders` se trouve dans `build/` (`build/Debug/` avec Visual Studio), avec une copie du dossier `assets/`.

## Touches

| Touche | Action |
| --- | --- |
| Entrée | Commencer une partie |
| Flèches gauche et droite, ou A et D | Déplacer le canon |
| Espace | Tirer |
| R | Rejouer après une partie |
| M | Revenir au menu |
| F1 | Afficher les sous-systèmes actifs |

Raylib lit les touches selon leur position sur un clavier QWERTY.

## Organisation du code

| Dossier | Contenu |
| --- | --- |
| `src/Core` | Le moteur, le monde, le joueur local et la collection de sous-systèmes |
| `src/Engine` | Fenêtre, audio, entrées, ressources, sauvegarde, événements, debug. Ils vivent pendant tout le programme. |
| `src/World` | Flotte, canon, projectiles, collisions, score, règles, menu. Ils sont recréés à chaque changement de monde. |
| `src/Player` | Commandes et statistiques du joueur |
| `avant/main_tp1.cpp` | Le TP1 : le même jeu dans un seul fichier, gardé pour comparer. Il n'est pas compilé. |

- Un sous-système s'enregistre avec une macro (`REGISTER_WORLD_SUBSYSTEM`, par exemple). Il n'y a aucune liste à mettre à jour pour en ajouter un.
- `InitializeDependency` initialise d'abord les sous-systèmes dont il dépend. L'arrêt se fait dans l'ordre inverse.
- `ShouldCreateSubsystem` choisit ceux qui existent dans le menu et ceux qui existent en partie.
- Les événements passent par un bus à capacité fixe, et les projectiles par un tableau de taille fixe.
