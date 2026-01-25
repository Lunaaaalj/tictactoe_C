# Tic Tac Toe

A terminal-based Tic Tac Toe game implemented in C using the ncurses library. The game provides a clean, interactive interface with Vim-style keyboard navigation.

![Initialization of the window](img/img1.png)
![Winner screen](img/img2.png)

## Features

- **Interactive Terminal UI**: Built with ncurses for a responsive terminal interface
- **Vim-style Navigation**: Control the cursor using `hjkl` keys or arrow keys
- **Two-Player Mode**: Local multiplayer gameplay
- **Dynamic Window Centering**: Game board automatically centers when terminal is resized
- **Game Reset**: Play multiple rounds without restarting the program

## How It Works

### Architecture

The codebase is organized into three main components:

1. **`src/main.c`**: Contains the game loop and event handling
2. **`include/utils.h`**: Header file with type definitions and function declarations
3. **`include/utils.c`**: Implementation of utility functions for game logic and rendering

### Program Flow

1. **Initialization Phase**:
   - A 3×3 game board is initialized with all cells set to `CELL_EMPTY`
   - ncurses is initialized with color support and cursor settings
   - Terminal size is validated (minimum 11 rows × 20 columns)
   - A centered game window is created

2. **Game Loop**:
   - The program enters a main loop waiting for user input
   - Each key press is processed to either move the cursor or place a mark
   - After each move, the board is redrawn and checked for a winner
   - The game continues until a player wins, the board is full (stalemate), or the user quits

3. **Winner Detection**:
   - After each move, the board is checked for winning conditions
   - If a winner is found or the board is full, the result is displayed
   - Players can press Enter to reset the game or 'q' to quit

### Key Algorithms

#### Winner Detection Algorithm

The winner checking algorithm (`utils_check_winner`) uses a point-based system:

- **Cell Values**: 
  - `CELL_O` = +1
  - `CELL_X` = -1
  - `CELL_EMPTY` = 0

- **Win Conditions**:
  - Player O wins when a row, column, or diagonal sums to +3 (`WIN_SUM_O`)
  - Player X wins when a row, column, or diagonal sums to -3 (`WIN_SUM_X`)

- **Checking Process**:
  - For each row: sum all cell values horizontally
  - For each column: sum all cell values vertically
  - For diagonals: sum main diagonal (top-left to bottom-right) and anti-diagonal (top-right to bottom-left)
  - If any sum equals ±3, that player wins

This algorithm is efficient (O(n²) where n=3) and elegant, using arithmetic properties to detect wins without explicitly checking all possible winning patterns.

## Controls

| Key | Action |
|-----|--------|
| `h` or `←` | Move cursor left |
| `j` or `↓` | Move cursor down |
| `k` or `↑` | Move cursor up |
| `l` or `→` | Move cursor right |
| `Enter` | Place X or O in the selected cell |
| `q` | Quit the game |

**Note**: After a game ends, press `Enter` to start a new game or `q` to exit.

## Building and Running

### Prerequisites

- GCC compiler
- ncurses development library (`libncurses-dev` on Debian/Ubuntu)

### Build Instructions

```bash
gcc -o tictactoe src/main.c -lncurses
```

**Note**: The build command only needs `main.c` because it directly includes `utils.c` (see "Known Issues" section below for details on this unconventional pattern).

### Run the Game

```bash
./tictactoe
```

Make sure your terminal is at least 20 columns wide and 11 rows tall.

## Code Structure

### Data Types

- **`Cell`**: Enum representing the state of a board cell (`CELL_EMPTY`, `CELL_X`, `CELL_O`)
- **`player`**: Enum representing players (`PLAYER_X`, `PLAYER_O`, `PLAYER_NAN` for no player)

### Key Functions

- **`utils_draw_board()`**: Renders the game board with the current cursor position and player turn
- **`utils_check_winner()`**: Determines if there's a winner using the sum-based algorithm
- **`utils_board_is_full()`**: Checks for stalemate condition
- **`utils_player_toggle()`**: Switches between players
- **`utils_reset()`**: Resets the game state for a new round
- **`utils_kill()`**: Cleans up ncurses resources and exits gracefully

## Potential Issues and Limitations

### Known Issues

1. **Header Include Pattern**: The code includes `utils.c` directly in `main.c` (line 3) instead of using `utils.h` and linking object files. This is unconventional and can cause issues with larger projects.
   - **Current Implementation**: `main.c` contains `#include "utils.c"` which is why the build command only needs to compile `main.c`
   - **Impact**: Works for this small project but doesn't follow best practices
   - **Recommendation**: Use proper header/source separation with `#include "utils.h"` in main.c and compile both source files separately, then link them

2. **Terminal Size Dependency**: The game requires a minimum terminal size (20×11)
   - **Impact**: May crash or display incorrectly on very small terminals
   - **Mitigation**: The program checks terminal size on startup and resize events

3. **Hard-coded Board Size**: The board size is defined as a constant (`BOARD_SIZE = 3`)
   - **Impact**: Cannot easily create larger boards (e.g., 4×4 or 5×5)
   - **Note**: Changing this would require updates to window sizing logic

4. **No AI Opponent**: Currently only supports two-player local mode
   - **Future Enhancement**: Could add a computer player with minimax algorithm

5. **Limited Input Validation**: While the game prevents overwriting occupied cells, it doesn't provide explicit feedback for invalid moves
   - **Impact**: Users might not understand why their Enter key press didn't work

### Technical Limitations

- **Platform**: Requires Unix-like systems with ncurses support (Linux, macOS, WSL)
- **No Save/Load**: Game state is not persisted between sessions
- **Single Game Window**: Cannot run multiple games simultaneously
- **Color Scheme**: Uses default terminal colors, may not be visible on all color schemes

## Future Improvements

- Add single-player mode with AI opponent
- Implement difficulty levels (easy, medium, hard)
- Add score tracking across multiple rounds
- Support customizable board sizes
- Add sound effects (terminal beep)
- Improve error messages and user feedback
- Fix the include structure to follow C best practices

## License

This project is open source and available for educational purposes.
