# Arhitectură

`main` deține fereastra, traduce tastele în acțiuni și transmite starea curentă către `Renderer`. `LevelLoader` citește harta într-un `Level`. `World` deține terenul, jucătorul, cutiile și contorul. Pozițiile curente se află în entități. `Game` coordonează mutările, istoricul, alegerea nivelului și notificările. Numai aplicația și codul de randare folosesc raylib.

| Pattern GoF | Participanți și responsabilități |
| --- | --- |
| Factory Method | `EntityCreator` definește metoda virtuală `create`. `PlayerCreator` și `BoxCreator` aleg tipurile concrete. `World` primește fiecare entitate prin `unique_ptr`. |
| Flyweight | `AppearanceFactory` construiește la prima cerere câte un `EntityAppearance` pentru fiecare `AppearanceId`. `Renderer` folosește textura comună pentru entitățile de același tip. Destructoarele eliberează texturile înainte de închiderea ferestrei. |
| Command | `MoveCommand` implementează `Command` și transmite direcția către `World`. Rezultatul execuției indică dacă a avut loc o mutare. |
| Memento | `World` creează și restaurează instantanee cu pozițiile și contorul. `Game` stochează în `History` starea anterioară unei mutări reușite și o recuperează la Undo. |
| Observer | `Game` emite sincron evenimente tipizate către observatorii pe care îi deține. `HUDObserver` reține datele pentru afișaj, iar `LoggerObserver` scrie evenimentele într-un flux. |

## Dependențe și instabilitate

Măsurarea folosește muchiile directe dintre pachetele din [diagrama de pachete](uml/packages.puml). Fiecare pereche orientată se numără o dată. Biblioteca standard, raylib și testele sunt în afara măsurării. `Ca` numără pachetele dependente, iar `Ce` numără pachetele folosite. `I = Ce / (Ca + Ce)`. Pentru un pachet izolat, raportul este nedefinit și se marchează cu „—”.

| Pachet | Ca | Ce | I |
| --- | ---: | ---: | ---: |
| Aplicație | 0 | 2 | 1,00 |
| Game | 1 | 5 | 0,83 |
| Rendering | 1 | 4 | 0,80 |
| World | 3 | 3 | 0,50 |
| Commands | 1 | 2 | 0,67 |
| History | 2 | 1 | 0,33 |
| Observers | 2 | 0 | 0,00 |
| Entities | 2 | 1 | 0,33 |
| Grid | 6 | 0 | 0,00 |

Tipurile mici înrudite sunt grupate în același antet, iar coordonatele și direcțiile se află în pachetul comun `Grid`. Astfel, entitățile și memento-urile pot folosi coordonate fără a depinde de `World`.
