# TP6 A — Bibliothèques à la main

Depuis la racine du dépôt, compile les objets puis crée la bibliothèque statique :

```sh
mkdir -p build/tp6/static
g++ -std=c++23 -Iinclude -c src/regles.cpp -o build/tp6/static/regles.o
g++ -std=c++23 -Iinclude -c src/calculs.cpp -o build/tp6/static/calculs.o
ar rcs build/tp6/static/libuincalculs.a build/tp6/static/regles.o build/tp6/static/calculs.o
g++ -std=c++23 -Iinclude tp6/manual-library/demo.cpp build/tp6/static/libuincalculs.a -o build/tp6/static/demo
./build/tp6/static/demo
```

Pour la bibliothèque partagée :

```sh
mkdir -p build/tp6/shared
g++ -std=c++23 -fPIC -Iinclude -shared src/regles.cpp src/calculs.cpp -o build/tp6/shared/libuincalculs.so
g++ -std=c++23 -Iinclude tp6/manual-library/demo.cpp -Lbuild/tp6/shared -luincalculs -o build/tp6/shared/demo
LD_LIBRARY_PATH=build/tp6/shared ./build/tp6/shared/demo
env -u LD_LIBRARY_PATH ./build/tp6/shared/demo
```

La dernière commande montre l’échec attendu quand le chargeur ne trouve pas la bibliothèque. Pour examiner les symboles et dépendances :

```sh
nm -C build/tp6/static/calculs.o
nm build/tp6/static/calculs.o
c++filt _ZN3uin8arrondirEdi
ldd build/tp6/shared/demo
ls -l build/tp6/static/demo build/tp6/shared/demo
```

`T` marque les symboles définis dans l’objet ; `U` marque les symboles fournis par une autre bibliothèque au moment de l’édition des liens.
