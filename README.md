# Minesweeper Console Game

## CS-203: Data Structures Project

A console-based Minesweeper game developed in C++ using Object-Oriented Programming (OOP) and Data Structures. The project demonstrates the practical application of 2D arrays, stacks, queues, deques, and graph traversal algorithms.

## Project Overview

The game consists of a 9×9 grid containing exactly 10 randomly placed mines. The player's objective is to reveal all 71 safe cells without revealing a mine.

## Features

- 9×9 game board with 10 randomly placed mines.
- Two-board model for internal data and player display.
- Automatic calculation of neighboring mines.
- Automatic cascade revealing of empty cells.
- Depth-First Search (DFS) using Stack.
- Breadth-First Search (BFS) using Queue.
- Undo functionality with a maximum of three undos per game.
- Flagging and unflagging cells.
- Winning and losing conditions.
- Input validation and boundary checking.
- Estimated remaining mines counter.
- Remaining undos counter.
- Revealed safe cells counter.
- DFS and BFS performance comparison.

## Data Structures Used

| Data Structure | Purpose |
|---|---|
| 2D Arrays | Store the internal board and display board. |
| Stack | Implement Depth-First Search (DFS). |
| Queue | Implement Breadth-First Search (BFS). |
| Deque | Store previous board states for undo operations. |
| Vector | Support performance benchmarking and large-grid experiments. |

## Game Commands

| Command | Description |
|---|---|
| `r row col` | Reveal a cell. |
| `f row col` | Flag or unflag a cell. |
| `u` | Undo the previous move, maximum three times per game. |
| `q` | Quit the game. |

Row and column indices range from 0 to 8.

## Board Symbols

| Symbol | Meaning |
|---|---|
| `#` | Hidden cell |
| `F` | Flagged cell |
| `.` | Empty cell with no neighboring mines |
| `1–8` | Number of neighboring mines |
| `*` | Mine revealed after losing |

## Project Structure

| File | Description |
|---|---|
| `cell.h` | Cell class declaration |
| `cell.cpp` | Cell class implementation |
| `board.h` | Board class declaration |
| `board.cpp` | Board initialization, mine placement, and neighboring mine calculation |
| `Game.h` | Game class declaration and undo structure |
| `Game.cpp` | Game logic, DFS, BFS, undo, and performance experiments |
| `main.cpp` | Program entry point |

## Performance Comparison

DFS and BFS are compared using identical starting board states to ensure a fair comparison.

The project includes:

- 1,000 test runs on the standard 9×9 board.
- 100×100 large-grid experiment.
- 500×500 large-grid experiment.
- 1000×1000 large-grid experiment.

Both traversal algorithms successfully passed all three large-grid correctness checks.

The time complexity of DFS and BFS is O(V + E), where V represents the cells and E represents the connections between neighboring cells. For an N×N grid, the worst-case time and auxiliary space complexities are O(N²).

Actual execution times may vary depending on the computer, board configuration, and runtime conditions.

## How to Run

1. Clone or download the repository.
2. Open the `Minesweeper` folder.
3. Open `Minesweeper.sln` in Visual Studio 2022.
4. Build the solution using Ctrl + Shift + B.
5. Run the program using Ctrl + F5.
6. Wait for the performance experiments to complete.
7. Enter the game commands to start playing.

## Testing

The project has been tested for:

- Random mine placement.
- Cell revealing and automatic cascade.
- Flagging and unflagging.
- Undo functionality and undo limits.
- Undoing an entire cascade.
- Invalid commands and coordinates.
- Winning and losing conditions.
- DFS and BFS performance and correctness.

## Technologies Used

- C++
- Object-Oriented Programming
- Standard Template Library (STL)
- Visual Studio 2022
- Git and GitHub

## Team Members

### Neha Sahar

- Cell class implementation.
- Board class implementation.
- Two-board model.
- Random mine placement.
- Neighboring mine calculations.
- Board logic testing.

### Anisa Batool

- Game class implementation.
- Game menu and player interaction.
- Reveal and flag operations.
- Gameplay logic and control.

### Collaborative Work

- DFS and BFS implementation and integration.
- Undo functionality.
- Performance benchmarking.
- Integration and debugging.
- Gameplay testing.
- Technical documentation.

## Conclusion

This project demonstrates how fundamental data structures and algorithms can be applied to develop an interactive console-based game. It provides practical experience in algorithm implementation, performance analysis, object-oriented programming, problem-solving, and collaborative software development.
