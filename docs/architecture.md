# Arhitectură

`main` deține fereastra, traduce tastele în acțiuni și transmite starea curentă către `Renderer`. `LevelLoader` citește harta într-un `Level`. `World` deține terenul, jucătorul, cutiile și contorul. Pozițiile curente se află în entități. `Game` coordonează mutările, istoricul, alegerea nivelului și notificările. Numai aplicația și codul de randare folosesc raylib. [Diagrama UML de clase](uml/classes.puml)

## Factory Method

La intrarea într-un nivel sau la Reset, `World` primește coordonatele din `Level` și apelează metoda virtuală `EntityCreator::create(Position)` prin creatorul potrivit. `PlayerCreator` construiește un `Player`, iar `BoxCreator` construiește câte un `Box` pentru fiecare poziție de cutie. Ambele metode întorc un `std::unique_ptr<Entity>`. Proprietatea trece la `World` odată cu rezultatul apelului. [Creatori](../src/entities/entity_creator.h) · [Constructorul scenei](../src/world/world.cpp)

Șablonul se potrivește fiindcă cele două tipuri de entități au construcție proprie și pot fi deținute și mutate prin aceeași interfață. Creatorii decid ce obiect concret construiesc. Lumea decide ce creator cere pentru fiecare poziție și gestionează viața entităților.

## Flyweight

`Renderer::drawEntity` citește `AppearanceId` de la entitate și cere aspectul prin `AppearanceFactory::get`. La primul apel pentru un ID, `try_emplace` creează și stochează un `EntityAppearance` cu textura raylib. La cererile ulterioare, fabrica întoarce o referință la aceeași instanță. Fabrica aparține rendererului și eliberează texturile prin destructori înainte de închiderea ferestrei. [Cache-ul de texturi](../src/rendering/appearance_factory.h) · [Randarea entităților](../src/rendering/renderer.cpp)

Datele intrinseci sunt pixelii modelului grafic, comuni tuturor cutiilor. Datele extrinseci sunt celula și nuanța aplicată la desenare. O cutie de pe o țintă folosește aceeași textură cu altă nuanță, aleasă pe baza terenului din celula curentă. Partajarea elimină alocarea unei texturi GPU pentru fiecare cutie.

## Command

Fluxul unei apăsări este `main` → `Game::handle(Action)` → `Game::move(Direction)` → `MoveCommand::execute(World&)`. `MoveCommand` implementează interfața `Command`, păstrează direcția și transmite cererea către `World`, receptorul. `World::move` aplică regulile de coliziune și împingere și întoarce succesul către `Game`. [Intrarea de la tastatură](../src/main.cpp) · [Comanda](../src/commands/command.h) · [Coordonarea acțiunilor](../src/game.cpp)

Comanda se potrivește fiindcă o singură clasă exprimă intenția de deplasare în oricare dintre cele patru direcții. Interfața de execuție permite testarea intenției direct pe o tablă, iar reacția după mutare rămâne în `Game`.

## Memento

`World` este obiectul care creează și restaurează `WorldMemento`. Înainte de executarea comenzii, `Game::move` cere o copie a poziției jucătorului, a pozițiilor cutiilor și a contorului. După o mutare reușită, `Game` pune copia în stiva `History`. La Undo, `World::restore` aplică ultima copie, iar `Game` o scoate din stivă. Reset și trecerea la alt nivel golesc istoricul. [Instantaneul](../src/history/world_memento.h) · [Stiva](../src/history/history.h) · [Salvarea și restaurarea](../src/game.cpp)

O împingere modifică împreună poziția jucătorului, poziția cutiei și contorul de mutări. Memento permite reconstituirea exactă a acestor date și după ultima împingere care a rezolvat nivelul. Terenul aparține nivelului, iar progresul pe ținte se calculează din pozițiile restaurate.

## Observer

`Game` este subiectul și deține observatorii înregistrați prin `addObserver`. Primele date trimise unui observator descriu nivelul curent. La mutare, `notify` apelează sincron `Observer::onEvent` cu un `GameEvent`. O împingere care încheie nivelul produce în ordine `Moved` și `Won`. `HUDObserver` păstrează datele curente pentru afișare, iar `LoggerObserver` scrie evenimentele în fluxul primit la construcție. [Subiectul](../src/game.cpp) · [Evenimentele și observatorii](../src/observers/observer.h)

Același eveniment este util atât afișajului, cât și jurnalului. `Game` are nevoie doar de interfața de notificare, astfel încât un observator suplimentar se poate înscrie fără schimbarea regulilor. `Renderer` citește datele HUD și consultă lumea pentru tablă și progresul pe ținte.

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
