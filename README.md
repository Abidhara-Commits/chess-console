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

## ⚙️ How the System Works

To make the chess game functional in C++, the program tracks the current position, validates every move against chess rules, and repeats a clean turn loop until the game ends.

### 1. Core Data & Game State

All game information can live inside a single `GameState` struct (or set of variables passed by reference):

| Data | Suggested C++ Type | Purpose |
| :--- | :--- | :--- |
| Board | `char board[8][8]` | Stores piece letters (`K`/`k`, `Q`/`q`, ..., `.` for empty). Row `0` = rank `8` (Black side), row `7` = rank `1` (White side). |
| Players | `string whiteName, blackName` | Stores the two players' names entered at startup. |
| Active Turn | `bool whiteTurn` | `true` for White, `false` for Black; flips after each valid move. |
| Castling Rights | `bool wK, wQ, bK, bQ` | Tracks whether each king and rook has moved (or been captured). |
| *En Passant* Target | `int epRow, epCol` | Stores the skipped square right after a pawn moves two squares (or `-1, -1` if none). |
| 50-Move Counter | `int halfMoveClock` | Increments every half-move; resets to `0` on a pawn move or capture. Draw at `100` half-moves. |
| Position History | `vector<string>` | Stores a compact snapshot of the board + turn + castling + *en passant* square after each move to detect threefold repetition. |

### 2. Coordinate Mapping

Algebraic squares like `e4` are converted to 0-based array indices so the board prints upright:

- **Column (file):** `col = file - 'a'` (`'a'` → `0`, ..., `'h'` → `7`)
- **Row (rank):** `row = 8 - (rank - '0')` (`'8'` → `0`, ..., `'1'` → `7`)

### 3. Turn-by-Turn Flow

```mermaid
flowchart TD
    A["Setup: Read player names & initialize 8x8 board"] --> B["Display board & prompt active player"]
    B --> C["Read input (move or command)"]
    C --> D{"Special command?<br/>(resign / draw)"}
    D -- Yes --> E["Handle resignation or draw offer"]
    D -- No --> F["Parse algebraic notation<br/>(piece, disambiguation, capture, dest, promotion)"]
    F --> G{"Valid syntax &<br/>matching legal piece?"}
    G -- No --> H["Print clear error message"]
    H --> B
    G -- Yes --> I["Simulate move on board copy:<br/>is own king left in check?"]
    I -- Yes --> H
    I -- No --> J["Commit move + special rules<br/>(castling / en passant / promotion)"]
    J --> K["Update state (castling rights,<br/>en passant, 50-move clock, history)"]
    K --> L["Switch turn"]
    L --> M{"Game over?<br/>(checkmate / stalemate / draw)"}
    M -- No --> B
    M -- Yes --> N["Print final board & result"]
```

### 4. Key Rule Mechanics

- **Attack Detection (`isSquareAttacked`):** Given a target square and an attacking color, check if any opponent pawn, knight, bishop, rook, queen, or king attacks that square. This single helper powers **check**, **castling**, **checkmate**, and **stalemate**.
- **King Safety (Move Simulation):** Before applying a move, copy `board[8][8]` to a temporary board, apply the move on the copy, locate the moving player's king, and verify `!isSquareAttacked(...)`. If the king would be attacked, reject the move.
- **Disambiguation & Piece Lookup:** Scan the board for every piece belonging to the active player that matches the notation (piece letter, optional source file/rank like `b` in `Nbd2`, and legal movement to the destination).
  - **0 matches** → illegal/invalid move.
  - **1 match** → proceed to simulate and apply it.
  - **2+ matches** → ask the player to clarify which piece to move (e.g., `Nbd2`).
- **Legal Move Generation (`hasAnyLegalMove`):** Loop over all friendly pieces and try every possible target square using the same validation + simulation logic.
  - In check + no legal moves = **Checkmate**.
  - Not in check + no legal moves = **Stalemate**.
- **Draw Checks:**
  - **Insufficient material:** e.g., K vs K, K+B vs K, K+N vs K, or K+B vs K+B on same-colored squares.
  - **Threefold repetition:** Current position snapshot appears `3` times in `positionHistory`.
  - **50-move rule:** `halfMoveClock >= 100`.

---

## 🛠️ Steps to Code It

Follow these steps in order so you always have a compiling, testable program at each stage:

1. **Set Up the Project & Data Structures**
   - Build on the existing `main.cpp` (you can split into headers later if you want, or keep it organized with well-named functions). Reading both player names is already started there.
   - Define the piece helpers (e.g., `isWhite`, `isBlack`, `isEmpty`, `isEnemy`) and the `GameState` struct.
   - Write `initBoard()` to fill the starting chess position and reset the game state flags.

2. **Display the Board**
   - Write `printBoard()` to draw the 8×8 grid with borders, file labels (`a`–`h`), and rank labels (`8`–`1`).
   - Run and verify the initial board matches the diagram above.

3. **Build Coordinate Helpers & the Basic Game Loop**
   - Write `parseSquare()` (e.g., `"e4"` → `row=4, col=4`), `inBounds(row, col)`, and a simple `while (!gameOver)` loop that displays the board, prompts the current player, and handles `resign` and `draw` commands.

4. **Implement Piece Movement & Path Checking**
   - Write `isPathClear(r1, c1, r2, c2)` for sliding pieces (rook, bishop, queen) so they cannot jump over other pieces.
   - Write `canPieceMove(board, r1, c1, r2, c2, state)` handling the geometric movement and capture rules for all 6 pieces (`P`, `N`, `B`, `R`, `Q`, `K`).

5. **Parse Short Algebraic Notation (SAN)**
   - Strip optional trailing `+` or `#` markers.
   - Detect castling (`O-O`, `O-O-O`), promotion (`=Q`, `=R`, `=B`, `=N`), capture flag (`x`), piece letter (default to pawn if omitted), optional disambiguation file/rank, and the destination square.
   - Store the parsed result in a `ParsedMove` struct and return clear error messages on bad input formatting.

6. **Find the Source Piece & Resolve Ambiguity**
   - Search the board for all pieces of the active player that match the `ParsedMove` and pass `canPieceMove`.
   - Reject if `0` pieces match (with a helpful reason) or if `>1` pieces match without disambiguation.

7. **Add Attack Detection & King Safety**
   - Implement `findKing(board, isWhite)` and `isSquareAttacked(board, r, c, byWhite)`.
   - Before confirming any move, copy the board, apply the move tentatively, and reject it if the player's own king is left in check. (This automatically prevents illegal moves while in check and protects pinned pieces.)

8. **Implement Special Moves & State Updates**
   - **Castling:** Verify castling rights are still `true`, squares between king and rook are empty, and the king is not currently in check nor passing through or landing on an attacked square. Move both king and rook.
   - ***En Passant*:** When a pawn moves two squares, save the skipped square as `epRow, epCol` (clear it on any other move). Allow a diagonal pawn move to that square and remove the captured pawn behind it.
   - **Pawn Promotion:** When a pawn reaches rank `8` (White) or rank `1` (Black), require/apply the promotion piece (`Q`, `R`, `B`, or `N`).
   - Update castling rights whenever a king or rook moves or gets captured, update `halfMoveClock`, and push the board snapshot into `positionHistory`.

9. **Add End-of-Game & Draw Detection**
   - Implement `hasAnyLegalMove(state)`.
   - After switching turns, check in order: checkmate, stalemate, insufficient material, threefold repetition, 50-move rule.
   - Print a check warning when the active player is in check but still has legal moves.

10. **Test Edge Cases & Polish**
    - Test classic games and tricky positions:
      - *Fool's Mate* (`f3 e5 g4 Qh4#`) and *Scholar's Mate*
      - Castling blocked by check, pieces in the way, or after moving a rook/king
      - *En passant* (both legal right away and rejected on the next turn)
      - Pinned pieces (cannot move off the pin line) and disambiguated moves (`Nbd2`, `R1e2`)
      - Promotion (with and without capture), stalemate, and each draw rule
      - Messy/invalid inputs (empty line, typos, out-of-range squares, wrong color piece)
    - Clean up messages so every prompt and error clearly tells the player what to do next, then update the Roadmap checkboxes as you complete each step.

---

## 👤 Author

**Eyuel Fasika Ashe**  
Final Lab Project — Computer Programming Class

Thanks for checking out my project! ⭐