# Chess Game – C Project

A fully-featured, text-based chess game written in C11.

**Team:** Mohamed Assam, Abdelmoujib Bricha

---

## Compilation

```bash
gcc -std=c11 -Wall -Wextra -g src/*.c -o chess.exe -Iinclude -lm
```

Or with `make`:

```bash
make
```

## Execution

```bash
./chess.exe
```

## How to play

* Enter moves in **coordinate notation**: `e2e4` (from-square then to-square).
* For **pawn promotion**, append the piece letter: `e7e8q` (queen), `e7e8r`, `e7e8b`, `e7e8n`.  
  If no piece is specified, the pawn is automatically promoted to a queen.
* Type `resign` to resign, or `quit` / `exit` to end the game immediately.

## Features

| Feature | Status |
|---------|--------|
| All standard piece moves | ✅ |
| Castling (king-side & queen-side) | ✅ |
| En passant | ✅ |
| Pawn promotion | ✅ |
| Check detection | ✅ |
| Checkmate detection | ✅ |
| Stalemate detection | ✅ |
| 50-move rule | ✅ |
| Illegal-move rejection | ✅ |

## Project structure

```
.
├── include/
│   └── chess.h      # types, macros, function declarations
├── src/
│   ├── board.c      # board initialisation and display
│   ├── moves.c      # move validation and application
│   ├── game.c       # input parsing and game loop
│   └── main.c       # entry point
└── Makefile
```
