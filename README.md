# Sokoban

Joc de puzzle pe grilă, scris în C++17 cu raylib. Împinge cutiile până când fiecare țintă este ocupată. Jocul are trei niveluri.

## Compilare și rulare

Rulează comenzile din rădăcina repo-ului.

```sh
make -j4
make run
make test
make test-graphics
```

- **Săgeți** pentru deplasare și împingerea unei cutii.
- **Z** pentru a reveni cu o mutare, inclusiv după victorie.
- **R** pentru a reîncepe nivelul curent.
- **N** pentru nivelul următor, după rezolvarea celui curent.
- **Esc** pentru ieșire.

Buildul grafic implicit vizează Linux x86-64 cu un compilator C++17, GNU Make și bibliotecile runtime X11 și OpenGL. Fereastra și testele grafice au nevoie de un server X11 cu OpenGL. Testele de logică necesită doar compilatorul și Make.

Repo-ul conține biblioteca statică și antetul preluate din [raylib 5.5 pentru Linux x86-64](https://github.com/raysan5/raylib/releases/tag/5.5), precum și [doctest 2.4.11](https://github.com/doctest/doctest/releases/tag/v2.4.11). Compilarea nu descarcă dependențe. Pentru altă platformă, folosește o bibliotecă raylib compatibilă și ajustează `RAYLIB_LDLIBS`. Licențele componentelor sunt în `extern/`.

Pentru o verificare rapidă a aplicației, `./build/roboban --smoke` deschide o fereastră ascunsă, desenează un cadru și închide aplicația.
Într-un mediu fără ecran care are Xorg și driverul dummy, rulează `sh scripts/check-graphics-headless.sh` pentru testele grafice și verificarea de pornire.

## Niveluri și arhitectură

Fișierele din `assets/levels/` conțin câte un rând de caractere pentru fiecare rând al tablei. `0` înseamnă podea, `1` perete, `2` jucător, `3` cutie și `4` țintă. Nivelurile trebuie să fie dreptunghiulare, să conțină exact un jucător, cel puțin o țintă și suficiente cutii pentru toate țintele.

Vezi [arhitectura și dependențele](docs/architecture.md), [diagramele UML](docs/uml/) și [planul și rezultatele testelor](docs/tests/validation.md).
