# WARP.md

This file provides guidance to WARP (warp.dev) when working with code in this repository.

## Project Overview

A classic Tetris game implementation for Windows using pure Win32 API with no external dependencies. The game is written in C++ and uses the Windows GDI for rendering.

## Build Commands

### Build the project
```powershell
build.bat
```

### Manual compilation (if needed)
```powershell
cl /EHsc /W3 /D_UNICODE /DUNICODE /Fe:tetris.exe main.cpp tetris.cpp user32.lib gdi32.lib
```

### Run the game
```powershell
.\tetris.exe
```

## Prerequisites

- Windows operating system
- Visual Studio with MSVC compiler or Windows SDK
- Developer Command Prompt for Visual Studio (required for `cl` compiler)

**Important:** All build commands must be run from "Developer Command Prompt for Visual Studio" or "x64 Native Tools Command Prompt for VS" to have access to the MSVC compiler.

## Architecture Overview

### Three-Layer Architecture

1. **Game Logic Layer** (`tetris.cpp`, `tetris.h`)
   - Platform-independent core game mechanics
   - Board state management (10x20 grid)
   - Tetromino piece logic with rotation system
   - Collision detection, line clearing, and scoring

2. **Rendering & Window Management** (`main.cpp`)
   - Win32 API window creation and message handling
   - GDI-based rendering of game board and pieces
   - Timer-based game loop (starts at 500ms, speeds up with score)
   - Input handling via WM_KEYDOWN messages

3. **Data Structures** (`tetris.h`)
   - Tetromino structure stores all 4 rotation states as coordinate arrays
   - Each piece defined as `blocks[rotation][block_index][x/y]`
   - Board represented as 2D integer array where values indicate piece types

### Key Design Patterns

**Separation of Concerns:** Game logic is completely isolated from Win32/rendering code. The `TetrisGame` class has no Win32 dependencies and could theoretically be ported to other platforms.

**Rotation System:** Each tetromino stores 4 pre-calculated rotation states rather than computing rotations dynamically. This simplifies collision detection and ensures consistent piece behavior.

**Global State Architecture:** Uses global variables (`g_game`, `g_hwnd`, `g_brushes`) for Win32 event handlers to access game state. This is a common pattern in Win32 programming where callback functions cannot easily capture context.

### Game Loop Flow

1. **Timer callback** (`OnTimer`) triggers every N milliseconds (decreases with score)
2. Calls `TetrisGame::MoveDown()`
3. If collision detected:
   - Lock piece to board via `LockPiece()`
   - Check for completed lines via `ClearLines()`
   - Spawn new piece via `SpawnNewPiece()`
   - Check for game over (collision on spawn)
4. Invalidate window to trigger repaint

### Rendering Pipeline

The `OnPaint` function follows this sequence:
1. Draw dark board background
2. Iterate through 20x10 board grid, rendering locked pieces
3. Draw empty cell grid lines
4. Render current falling piece (if game active)
5. Draw score/lines text overlay
6. Display game over text if applicable

### Collision Detection

`CheckCollision(x, y, rotation)` validates if a piece can exist at given position by:
- Checking all 4 blocks against board boundaries
- Checking against existing locked pieces (with special handling for negative Y during spawn)
- Returns true if any block would collide

### Coordinate System

- Board uses row-major indexing: `board[y][x]`
- Y increases downward (top = 0, bottom = 19)
- X increases rightward (left = 0, right = 9)
- Pieces spawn at `(BOARD_WIDTH/2 - 1, 0)` which is approximately center-top

## File Responsibilities

- **main.cpp**: Window lifecycle, Win32 message pump, rendering, input handling, timer management
- **tetris.cpp**: All game mechanics, piece spawning, movement, rotation, collision, line clearing, scoring
- **tetris.h**: Public interface between game logic and rendering layer, data structure definitions
- **build.bat**: Simple wrapper around MSVC compiler invocation

## Important Constants

- `BOARD_WIDTH = 10`: Game board width in cells
- `BOARD_HEIGHT = 20`: Game board height in cells
- `blockSize = 25`: Pixel size of each tetromino block (in main.cpp)
- Timer intervals: Start at 500ms, decrease by 50ms per 1000 points (minimum 100ms)

## Scoring System

- 1 line: 100 points
- 2 lines: 300 points
- 3 lines: 500 points
- 4 lines: 800 points

Score increases speed: every 1000 points reduces timer interval by 50ms (capped at 100ms minimum).

## Controls (for reference when testing)

- Arrow keys: Move left/right/down
- Up arrow or Space: Rotate piece
- R key: Restart after game over
