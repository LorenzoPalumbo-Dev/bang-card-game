# Bang! — terminal card game in C

A terminal version of the card game **Bang!** for 4–7 players, written in C99.
Programming course project, University of Cagliari (2023).

## Features

- Full deck loaded from a text file (`mazzo_bang.txt`): cards with value, suit and type
- Roles, life points, weapons with range, instant and lasting-effect cards
- Draw pile and discard pile, reshuffled when the deck runs out
- Turn loop with the available actions for each player
- Dynamic memory for players and decks (`calloc`/`realloc`/`free`)

## Structure

| File | Purpose |
|---|---|
| `main.c` | Game setup and turn loop |
| `Carte.c/.h` | Card types, suits and card logic |
| `EffectCarte.c/.h` | Card effects |
| `Mazzo.c/.h` | Deck loading, drawing, discarding |
| `Giocatore.c/.h` | Players, roles, life and hand |

## Build and run

```bash
gcc -std=c99 *.c -o bang
./bang
```

Or with CMake (copy the deck file next to the executable):

```bash
cmake -S . -B build && cmake --build build
cp mazzo_bang.txt build/ && cd build && ./1_bang__1_kill_
```

The game reads `mazzo_bang.txt` from the folder you run it in.
