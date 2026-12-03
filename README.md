# UIN-Campus

Projet C++23 du cours de programmation orientée objet. Il contient le fil rouge UIN-Campus et les TP 3 à 8 : statistiques, carnet de notes, tableau dynamique, modularité, carte de campus et cycle de vie.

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
./build/debug/app/uin-campus --version
./build/debug/app/uin-campus --aide
```

La configuration `debug` active AddressSanitizer et UndefinedBehaviorSanitizer. Pour une compilation optimisée :

```sh
cmake --preset release
cmake --build --preset release
```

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
