# Chess Engine

A local two-player chess game built with C++20 and raylib.

The project provides legal piece movement, turn management, clocks, captures, check/checkmate detection, move history, and a graphical chessboard.

## Features

### Implemented

- Interactive 8x8 chessboard
- All six chess pieces
- Standard and capture movement
- Legal move validation
- Check and checkmate detection
- Captured-piece display
- Move history with algebraic-style square notation
- Automatic turn switching
- Draw System (Stalemate, Insufficient Material or Insufficient Material Vs Time out)

### Planned

- Castling
- En passant
- Pawn promotion
- Fifty-move and repetition draws
- Chess AI
- Move search and evaluation
- AI vs. AI mode
- Game review and saved moves

## Controls

- **Left click:** Select a piece
- **Left click on highlighted destination:** Move the piece
- **Left click enemy piece:** Capture it
- **Mouse wheel:** Scroll the move history

## Requirements

- C++20-compatible compiler
- CMake 4.1 or newer
- Git
- Internet access during the initial build so CMake can download raylib 5.5

## Building

Clone the repository:

```bash
git clone https://github.com/RizatdinovNail/Chess_Engine.git
cd Chess_Engine
```

Configure and build: 
```bash
cmake -S . -B build
cmake --build build
```

## Running 
After a successful build, run: 
```bash
build/Chess_Engine.exe
```
On platforms that place executables in a configuration directory:
```bash
build/Debug/Chess_Engine.exe
```
Run the executable from the repository root so that its `assets` directory can be located.

## Project Structure
```bash
Chess_Engine/
├── assets/
│   ├── ChessPieces/       # Piece and board textures
│   └── Font/              # Application fonts
├── include/
│   ├── chess/             # Board and piece declarations
│   ├── game/              # Player and game declarations
│   └── utilities/         # Types and shared resources
├── src/
│   ├── chess/             # Board and piece implementations
│   ├── game/              # Game loop, UI, and player logic
│   └── main.cpp
├── CMakeLists.txt
└── LICENSE
```

## Architecture
- `Board` owns the 8x8 grid and manages piece movement and chess state.
- `Piece` and its subclasses define movement rules for each piece type.
- `Game` manages input, turns, timers, UI and game results.
- `Player` represents each side and maintains clock and captured-piece state.
- `PieceAssets` loads and exposes the raylib textures.

## Dependencies 
raylib 5.5 - windowing, rendering, input, and texture support
raylib is fetched automatically through CMake FetchContent.

## License
This project is licensed under the MIT License.

