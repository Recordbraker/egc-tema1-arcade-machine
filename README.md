# EGC Tema 1 - Arcade Machine

Tema 1 la Elemente de Grafica pe Calculator, realizata in C++ si OpenGL pe framework-ul de laborator EGC.

Enunt: https://ocw.cs.pub.ro/courses/egc/teme/2025/01

## Demo

Video gameplay: [assets/demo/demo-tema1.mp4](assets/demo/demo-tema1.mp4)

Winner screen:

<img src="assets/screenshots/winner-screen-tema1.jpeg" alt="Winner screen Tema 1" width="520">

## Descriere

Proiectul implementeaza un joc de tip Breakout pornind de la editorul de nava cerut in tema. Jucatorul isi construieste paleta/nava pe o grila 2D, iar configuratia valida este folosita apoi in scena de joc.

## Functionalitati

- editor 2D pentru constructia navei pe grila
- drag and drop pentru plasarea blocurilor
- click dreapta pentru stergerea blocurilor
- validare de conectivitate si limita de blocuri
- buton de start verde/rosu in functie de validarea navei
- gameplay Breakout cu paleta construita de jucator
- bila, coliziuni cu peretii, paleta si caramizile
- scor, vieti si stare de game over / win
- caramizi colorate, inclusiv efect de micsorare la distrugere
- fundal cu stele animate

## Controale

- Mouse stanga: drag and drop in editor
- Mouse dreapta: sterge bloc din grila editorului
- Sageata stanga / dreapta: misca paleta
- Space: lanseaza bila
- R: reset joc
- P: elimina caramizile speciale

## Structura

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
```

## Rulare

Repo-ul contine doar codul propriu, nu framework-ul complet.

1. Descarca / deschide framework-ul oficial EGC.
2. Copiaza continutul folderului `src/` din acest repo peste folderul `src/` din framework.
3. Build si run din proiectul framework-ului.

`src/main.cpp` este deja setat pe:

```cpp
World *world = new m1::Tema1();
```

## Media

- `assets/demo/demo-tema1.mp4`
- `assets/screenshots/winner-screen-tema1.jpeg`
