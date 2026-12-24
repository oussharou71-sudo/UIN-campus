# UIN-Campus

Projet C++23 du cours de programmation orientée objet. Il contient le fil rouge UIN-Campus et les TP 3 à 13, jusqu’au polymorphisme dynamique.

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
./build/debug/app/uin-campus-tp10
./build/debug/app/uin-campus-tp10-verifications
./build/debug/app/uin-campus-tp11
./build/debug/app/uin-campus-tp12
./build/debug/app/uin-campus-tp12-verifications
./build/debug/app/uin-campus-tp13
./build/debug/app/uin-campus-tp13-verifications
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

## TP10 et fil rouge

Le programme `uin-campus-tp10` planifie des examens, refuse les créneaux invalides et détecte les conflits de salle. Le compteur augmente dans `Examen::planifier` après validation. Une copie ne crée donc pas une nouvelle planification. L’ami caché `seChevauchent` pourrait utiliser les accesseurs publics. Son accès privé sert ici à illustrer l’amitié. Le compteur partagé dépend des appels précédents et nécessiterait une synchronisation en cas d’accès concurrents.

Le programme principal propose une attribution automatique du matricule lorsque la saisie est vide. Un matricule manuel doit suivre le format `UIN-AAAA-NNN`, avec un numéro de 001 à 999. Un doublon est signalé à l’inscription. Le classement attribue le même rang aux moyennes égales au centième, puis saute le rang suivant selon la convention 1, 2, 2, 4.

## TP11 et fil rouge

Le programme `uin-campus-tp11` vérifie les opérations sur les matrices, affiche les moyennes pondérées de quatre étudiants et vérifie les comparaisons, les formateurs et les littéraux de notes. La matrice est stockée dans un vecteur aplati. Les dimensions incompatibles déclenchent une exception.

Les relevés affichent désormais le meilleur résultat. Les types `Note` et `Matricule` se comparent et s’affichent directement avec les flux et `std::format`. `Mention` dispose aussi d’un formateur. Les littéraux `14.5_note` et `16_note` sont disponibles après `using namespace uin::litteraux;`.

## TP12 et fil rouge

Le TP12 compare le diamant classique, l’héritage virtuel et un contrat de monitorat facultatif par composition. Le programme principal utilise la base `Personne` pour les étudiants, enseignants et administratifs.

Le chapitre 12 illustre la résolution statique des méthodes. Depuis le chapitre 13, `nomComplet()` est virtuelle et les visas affichent aussi le titre de l’enseignant.

## TP13 et fil rouge

Le TP13 simule les notifications par SMS et courriel. La méthode `envoyer` valide les données avant la transmission et compte uniquement les envois réussis. L’interface d’accusé de réception est disponible pour le courriel.

La méthode `envoyer` reste non virtuelle pour garantir la validation et le comptage. Un nouveau canal fournit la validation et la transmission par ses méthodes virtuelles privées. Le `dynamic_cast` vérifie la présence de la capacité facultative d’accusé de réception. `get()` fournit un pointeur observateur sans transférer la propriété du `unique_ptr`.

Le programme principal affiche un annuaire polymorphe et propose trois modes d’évaluation pour chaque UE. Le contrôle continu et l’examen sont pondérés selon le pourcentage choisi. La moyenne des devoirs et l’examen seul sont aussi disponibles.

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
