# Plan și rezultate de testare

Verificări efectuate pe Debian 13 x86-64, cu GCC, raylib 5.5 și Mesa llvmpipe într-o sesiune Xorg virtuală.

| Verificare | Acoperire | Rezultat |
| --- | --- | --- |
| `make -j4 all test` după `make clean` | Compilare și linkare. Parsarea hărților, coliziuni, împingere, victorie, Undo, Reset, Factory Method, Command, Memento și Observer. Soluții pentru cele trei niveluri. | 9 teste și 70 de aserțiuni trecute |
| `make test-graphics` | Identitatea Flyweight pentru același ID, texturi distincte pentru ID-uri diferite și verificarea pixelilor după o mutare. | 2 teste și 12 aserțiuni trecute |
| `./build/roboban --smoke` | Pornirea executabilului, desenarea unui cadru și eliberarea texturilor înainte de închiderea ferestrei. | Trecut |
| Comenzi de la tastatură în fereastra jocului | Împingere, victorie, Undo, trecerea la nivelul următor, Reset și ieșire cu Esc prin evenimente X11 de tastatură. | Trecut |

`sh scripts/check-graphics-headless.sh` reproduce verificările grafice pe un server Xorg temporar.
