# Chess Console ♟️

![Language](https://img.shields.io/badge/Language-C%2B%2B-blue?logo=cplusplus&logoColor=white)
![Interface](https://img.shields.io/badge/Interface-Terminal-lightgrey)
![Status](https://img.shields.io/badge/Status-In%20Development-orange)

A complete two-player chess game built in **C++** that runs right in your terminal!

This is my final lab project for my **Computer Programming** class. Players simply enter their names, view the board directly in the console, and take turns entering their moves to play a full game of chess.

---

## ✨ Features

- **Two-Player Mode:** Enter both players' names at the start and play head-to-head.
- **Visual Terminal Board:** A clean text-based 8×8 chessboard displayed after every turn.
- **Easy Piece Reading:** Capital letters for one player, lowercase letters for the other — no confusion about whose pieces are whose.
- **Standard Move Notation:** Play naturally with short algebraic moves like `Qd4` (move the Queen to `d4`).
- **Complete Chess Rules:** Supports all standard and special chess moves, check, checkmate, and draws.
- **Friendly Error Handling:** Invalid or illegal moves show a clear message and let you try again without losing your turn or crashing the game.

---

## 🧩 Board & Pieces

Each piece is represented by a single letter (`n`/`N` is used for Knight so it doesn't clash with King):

| Piece | White (UPPERCASE) | Black (lowercase) |
| :--- | :---: | :---: |
| King | `K` | `k` |
| Queen | `Q` | `q` |
| Rook | `R` | `r` |
| Bishop | `B` | `b` |
| Knight | `N` | `n` |
| Pawn | `P` | `p` |
| Empty | `.` | `.` |

```text
    a   b   c   d   e   f   g   h
  +---+---+---+---+---+---+---+---+
8 | r | n | b | q | k | b | n | r | 8   (Black)
  +---+---+---+---+---+---+---+---+
7 | p | p | p | p | p | p | p | p | 7
  +---+---+---+---+---+---+---+---+
6 | . | . | . | . | . | . | . | . | 6
  +---+---+---+---+---+---+---+---+
5 | . | . | . | . | . | . | . | . | 5
  +---+---+---+---+---+---+---+---+
4 | . | . | . | . | . | . | . | . | 4
  +---+---+---+---+---+---+---+---+
3 | . | . | . | . | . | . | . | . | 3
  +---+---+---+---+---+---+---+---+
2 | P | P | P | P | P | P | P | P | 2
  +---+---+---+---+---+---+---+---+
1 | R | N | B | Q | K | B | N | R | 1   (White)
  +---+---+---+---+---+---+---+---+
    a   b   c   d   e   f   g   h
```

---

## 🎮 Supported Moves & Rules

Players enter moves using standard chess notation:

| Move | Example | Description |
| :--- | :--- | :--- |
| Pawn move | `e4` | Move a pawn forward to `e4` |
| Piece move | `Qd4`, `Nf3` | Move a piece to the given square |
| Capture | `Bxf6`, `exd5` | Capture an opponent's piece |
| Disambiguation | `Nbd2` | Specify which piece moves when two can reach the same square |
| Castling | `O-O`, `O-O-O` | Kingside and queenside castling |
| En passant | `exd6` | Capture a pawn that just jumped two squares |
| Pawn promotion | `e8=Q` | Promote a pawn to Queen (`Q`), Rook (`R`), Bishop (`B`), or Knight (`N`) |
| Check / Checkmate | `Qh5+`, `Qxf7#` | Automatically detects check and ends the game on checkmate |
| Draws & Commands | `draw`, `resign` | Handles stalemate, insufficient material, threefold repetition, 50-move rule, draw offers, and resignation |

---

## 🚫 Invalid Moves

If a player types something invalid — like a bad format, an off-board square, a blocked path, moving an opponent's piece, or a move that leaves their own king in check — the game will politely reject it, explain what went wrong, and ask the same player to enter a valid move.

---

## 🚀 How to Run (Coming Soon)

Once the source files are added, compile and run with any C++ compiler:

```bash
g++ main.cpp -o chess-console
./chess-console
```

---

## 🗺️ Roadmap

- [ ] Two-player setup and board display
- [ ] Move input parsing and basic piece movement
- [ ] Special moves (castling, *en passant*, pawn promotion)
- [ ] Check, checkmate, and draw detection
- [ ] Invalid move handling and final polish

---

## 👤 Author

**Eyuel Fasika Ashe**  
Final Lab Project — Computer Programming Class

Thanks for checking out my project! ⭐
