# Sokoban

Joc de puzzle pe grilă, scris în C++17 cu raylib. Împinge câte o cutie până când fiecare țintă este ocupată. Contorul `Goals` arată progresul, iar cutiile aflate pe ținte devin verzi. Tabla se redimensionează odată cu fereastra.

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

| Nivel | Tablă | Cutii | Obstacolul principal |
| --- | --- | --- | --- |
| 1 | 9 × 9 | 2 | Cutiile traversează o intersecție comună și trebuie întoarse spre două camere. |
| 2 | 9 × 11 | 3 | Cutiile împart căile spre țintele din dreapta. Spațiul rămas în jurul lor contează. |
| 3 | 11 × 13 | 4 | Coridoarele leagă zone îndepărtate, iar unele împingeri cer ocoluri pentru a ajunge în spatele cutiei. |

Fișierele din `assets/levels/` conțin câte un rând de caractere pentru fiecare rând al tablei. `0` înseamnă podea, `1` perete, `2` jucător, `3` cutie și `4` țintă. Nivelurile trebuie să fie dreptunghiulare, să conțină exact un jucător, cel puțin o țintă și suficiente cutii pentru toate țintele.

Vezi [rolul celor cinci șabloane GoF și dependențele între pachete](docs/architecture.md), [diagramele UML](docs/uml/) și [planul și rezultatele testelor](docs/tests/validation.md).
