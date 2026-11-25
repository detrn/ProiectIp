# Plan și rezultate de testare

Verificări efectuate pe Linux x86-64, cu GCC, raylib 5.5 și Mesa llvmpipe într-o sesiune Xorg virtuală. Suita grafică a trecut și cu OpenGL 3.3.

| Verificare | Acoperire | Rezultat |
| --- | --- | --- |
| `make -B -j4 all test` | Recompilare completă. Parsarea hărților, coliziuni, împingere, progresul pe ținte, victorie, Undo, Reset, Factory Method, Command, Memento și Observer. | 9 teste și 235 de aserțiuni trecute |
| `make test-graphics` | Identitatea Flyweight pentru același ID și texturi distincte pentru ID-uri diferite. Randarea este verificată înainte de mutare, după ocuparea unei ținte și după Undo. | 2 teste și 25 de aserțiuni trecute |
| `./build/roboban --smoke` | Pornirea executabilului, desenarea unui cadru și eliberarea texturilor înainte de închiderea ferestrei. | Trecut |
| Comenzi de la tastatură în fereastra jocului | Soluțiile pentru toate nivelurile, Undo după victorie, trecerea între niveluri, redimensionare, Reset și ieșire cu Esc. | Trecut |

Traseele verificate prin `Game::handle` și apoi redate de la tastatură rezolvă nivelurile în 23, 40 și 77 de mutări.

## Captura testului grafic

Logul de pe NVIDIA arăta că testul primea un cadru gol la prima citire și cadrul anterior la a doua. `LoadImageFromScreen` era apelat după ce `EndDrawing` schimba bufferele ferestrei. Conținutul disponibil în acel moment depinde de driver.

Testul desenează acum prin același `Renderer` într-un `RenderTexture2D` cu alte dimensiuni decât fereastra. Citește textura după `EndTextureMode` și aliniază imaginea la coordonatele tablei. Aserțiunile verifică poziția jucătorului, poziția cutiilor și nuanța aplicată doar cutiei care ocupă ținta. [Testul de integrare](../../tests/graphics.cpp)

`sh scripts/check-graphics-headless.sh` reproduce verificările grafice pe un server Xorg temporar.
