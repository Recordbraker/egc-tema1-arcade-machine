# EGC Tema 1 - Arcade Machine

Tema 1 la Elemente de Grafica pe Calculator, realizata in C++ si OpenGL pe framework-ul de laborator EGC.

Proiectul este un joc 2D de tip Breakout construit peste un editor de nava. Inainte de gameplay, jucatorul isi proiecteaza propria paleta/nava pe o grila, iar jocul porneste doar daca nava respecta regulile de constructie. Dupa start, nava devine paleta cu care trebuie lovita bila si distruse caramizile.

## Demo

<video controls width="100%" preload="metadata" poster="assets/screenshots/winner-screen-tema1.jpeg" src="https://raw.githubusercontent.com/Recordbraker/egc-tema1-arcade-machine/main/assets/demo/demo-tema1.mp4">
  Demo Tema 1
</video>

## Winner Screen

<img src="assets/screenshots/winner-screen-tema1.jpeg" alt="Winner screen Tema 1" width="520">

## Ce face proiectul

Jocul are doua faze clare:

1. **Editorul de nava** - alegi cum arata paleta/nava folosind blocuri plasate pe o grila.
2. **Gameplay-ul Breakout** - nava construita devine paleta, iar scopul este sa distrugi caramizile fara sa pierzi toate vietile.

In editor, nava trebuie sa fie valida inainte sa poti apasa start. Am implementat verificari pentru conectivitatea blocurilor si pentru limita de resurse, astfel incat sa nu poata porni o configuratie rupta sau imposibila. Butonul de start este verde cand nava este valida si rosu cand nu este.

In joc, bila ricoseaza din pereti, din paleta si din caramizi. Lovitura in paleta schimba unghiul bilei in functie de zona de impact, ceea ce da control mai bun asupra directiei. Caramizile sunt colorate diferit, scorul creste pe masura ce sunt distruse, iar jocul se termina cu win sau game over.

## Functionalitati implementate

- editor 2D pentru construirea navei pe grila
- plasare si stergere de blocuri cu mouse-ul
- verificare de conectivitate pentru nava
- limita de blocuri / resurse in editor
- buton de start dependent de validarea navei
- camera ortografica si randare 2D
- paleta generata din nava construita in editor
- bila cu miscare continua si coliziuni
- coliziuni cu pereti, paleta si caramizi
- modificarea unghiului bilei in functie de punctul lovit pe paleta
- scor, vieti, win screen si game over
- resetare rapida a jocului
- caramizi speciale si animatie de distrugere
- fundal animat cu stele
- layout scalat in functie de rezolutie

## Controale

- Mouse stanga: selecteaza si trage blocuri in editor
- Mouse dreapta: sterge blocuri din grila editorului
- Sageata stanga / dreapta: misca paleta in joc
- Space: lanseaza bila
- R: reseteaza jocul
- P: elimina caramizile speciale

## Detalii de implementare

Codul este separat in module:

- `Tema1.cpp/.h` coordoneaza scena si trecerea dintre editor si joc
- `editor.cpp/.h` contine logica de constructie, validare si input pentru editor
- `game.cpp/.h` contine gameplay-ul Breakout, scorul, vietile si coliziunile
- `object2D.cpp/.h` creeaza mesh-urile 2D folosite in scena
- `transform2D.h` contine transformarile 2D folosite la randare

Validarea conectivitatii foloseste o parcurgere BFS pe grila. Coliziunile sunt calculate manual pe pozitii 2D, iar randarea este facuta cu mesh-uri generate procedural si transformari de translatie / scalare.

## Structura repo

```text
src/
  main.cpp
  lab_m1/
    lab_list.h
    Tema1/
      Tema1.cpp/.h
      editor.cpp/.h
      game.cpp/.h
      object2D.cpp/.h
      transform2D.h
assets/
  demo/
    demo-tema1.mp4
  screenshots/
    winner-screen-tema1.jpeg
```

## Rulare

Repo-ul contine doar codul propriu si media pentru prezentare, nu framework-ul complet EGC.

1. Deschide framework-ul EGC complet.
2. Copiaza continutul folderului `src/` din acest repo peste folderul `src/` din framework.
3. Build si run din proiectul framework-ului.

`src/main.cpp` este deja setat pe:

```cpp
World *world = new m1::Tema1();
```

Enunt oficial: https://ocw.cs.pub.ro/courses/egc/teme/2025/01
