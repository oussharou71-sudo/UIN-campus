# UIN-Campus

Projet C++23 du cours de programmation orientée objet. Il contient le fil rouge UIN-Campus et les TP 3 à 9 : statistiques, carnet de notes, tableau dynamique, modularité, carte de campus, cycle de vie, copie et déplacement.

## Prérequis

- CMake 3.25 ou plus récent
- Ninja
- Un compilateur C++23 compatible avec `<format>` et `<print>` (GCC 14+, Clang 18+)

## Construire

```sh
cmake --preset debug
cmake --build --preset debug
```

## Exécuter

```sh
./build/debug/app/uin-campus
./build/debug/app/uin-campus-statistiques
./build/debug/app/uin-campus-carnet
./build/debug/app/uin-campus-tp5
./build/debug/app/uin-campus-tp7
./build/debug/app/uin-campus-tp8
./build/debug/app/uin-campus-tp9
./build/debug/app/uin-campus --version
./build/debug/app/uin-campus --aide
```

La configuration `debug` active AddressSanitizer et UndefinedBehaviorSanitizer. Pour une compilation optimisée :

```sh
cmake --preset release
cmake --build --preset release
```

Le TP9 vérifie les tableaux et la promotion, puis affiche les compteurs de copies et de déplacements. Pour mesurer les quatre variantes sur 1 000 tableaux de 10 000 notes, lancer la version optimisée avec la commande suivante.

```sh
./build/release/app/uin-campus-tp9 --mesures
```

Les durées dépendent de la machine et du compilateur. La variante avec `noexcept` permet au vecteur de déplacer les éléments lors des réallocations. Le fil rouge saisit maintenant les UE une fois, puis les notes des étudiants et affiche le classement.

Dans `tp9/`, `tableau_notes.hpp` sépare les affectations par copie et par déplacement. `tableau_notes_swap.hpp` utilise un seul opérateur par valeur et un échange. Les fichiers comptent respectivement 70 et 58 lignes après formatage. La seconde version centralise la libération dans le destructeur du paramètre échangé.

Sur une exécution avec GCC et la bibliothèque standard de cette machine, le `Traceur` avec `noexcept` a produit 0 copie et 6 déplacements pour `push_back` sans réserve. Sans `noexcept`, il a produit 3 copies et 3 déplacements. Avec `emplace_back` et réserve, les deux variantes ont produit 0 copie et 0 déplacement. La stratégie de capacité dépend de la bibliothèque standard.

## Formatage et analyse

```sh
clang-format -i include/uincampus/*.hpp src/*.cpp app/*.cpp
clang-tidy -p build/debug src/*.cpp app/*.cpp
```

Pour comparer le temps de construction avec des en-têtes précompilés :

```sh
cmake -S . -B build/no-pch -G Ninja -DCMAKE_BUILD_TYPE=Debug
time cmake --build build/no-pch
cmake -S . -B build/pch -G Ninja -DCMAKE_BUILD_TYPE=Debug -DUIN_ACTIVER_PCH=ON
time cmake --build build/pch
```

Les exercices séparés du TP 6 se trouvent dans `tp6/manual-library/` et `tp6/modules/`. Leurs commandes sont expliquées dans le README du premier dossier ; le second contient un petit projet CMake avec un module nommé C++20.

## Installer localement

```sh
cmake --preset release
cmake --build --preset release
cmake --install build/release --prefix "$HOME/.local"
"$HOME/.local/bin/uin-campus" --version
```
