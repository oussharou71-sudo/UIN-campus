# TP6 B — Module C++20

Ce mini-projet est séparé du fil rouge. Il requiert CMake 3.28+, Ninja 1.11+ et un compilateur avec la prise en charge des modules nommés.

```sh
cmake -S tp6/modules -B build/tp6/modules -G Ninja
cmake --build build/tp6/modules
./build/tp6/modules/demo
```

Le programme doit afficher `Bien`. Pour observer l’encapsulation, retire `export` devant `namespace uin` dans `regles.cppm` et reconstruis : `main.cpp` ne verra plus les déclarations. Une déclaration non exportée et une macro définie dans le module ne sont pas accessibles depuis `main.cpp`.

La disponibilité de `import std;` dépend du compilateur et de sa bibliothèque standard. Le projet conserve donc `#include <print>` dans `main.cpp` afin de compiler avec l’environnement du TP.
