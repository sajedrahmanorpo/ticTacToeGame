<p align="center">
  <img src="assets/logo.svg" alt="Tic-Tac-Toe" width="160">
</p>

<h1 align="center">Tic-Tac-Toe</h1>

<p align="center">
  <b>Unbeatable Tic-Tac-Toe in C++ using minimax</b><br>
  Minimax opponent · Input validation · Replay
</p>

<p align="center">
  English
</p>

<p align="center">
  <img alt="C++" src="https://img.shields.io/badge/C++-00599C">
  <img alt="minimax" src="https://img.shields.io/badge/minimax-20303c">
</p>

<p align="center">
  <a href="https://github.com/sajedrahmanorpo/ticTacToeGame/archive/refs/heads/main.zip">
    <img alt="Download ZIP" src="https://img.shields.io/badge/Download%20ZIP-e4573d?style=for-the-badge">
  </a>
</p>


---

A command-line Tic-Tac-Toe game written in C++. You play **X** against a
computer opponent (**O**) that uses the minimax algorithm, so it never
loses — the best result you can get is a draw.

## Features

- **Unbeatable computer opponent** — minimax evaluates every possible move
  and always picks an optimal one
- **Choice of first move** — go first as X, or let the computer start
- **Clear board display** — empty cells show their number (1–9), so you
  always know what to type
- **Input validation** — out-of-range moves, occupied cells, and
  non-numeric input are rejected with a message instead of crashing
- **Replay** — play as many rounds as you want without restarting

## How to play

Cells are numbered like a phone keypad:

```text
 1 | 2 | 3
 ---+---+---
 4 | 5 | 6
 ---+---+---
 7 | 8 | 9
```

On your turn, type the number of an empty cell and press Enter.

## Build and run

You need a C++ compiler such as `g++` (GCC/MinGW) or Clang. From the
repository root:

```bash
g++ -std=c++17 -Wall -Wextra -O2 -o ticTacToeGame ProjectsByUsingCPP/ticTacToeGame.cpp
./ticTacToeGame
```

On Windows (MinGW), compile the same way and run `ticTacToeGame.exe`
instead of `./ticTacToeGame`.

## Project structure

```text
ProjectsByUsingCPP/
  ticTacToeGame.cpp   # the whole game: board, minimax AI, input handling
```

## Tech

- Language: C++17
- Standard library only: `<iostream>`, `<vector>`, `<algorithm>`, `<limits>`, `<string>`
- Algorithm: minimax (game-tree search with depth-aware scoring, so the
  computer wins as fast as possible and delays a loss as long as possible)

## License

Released under the [MIT License](LICENSE).
