
#include "Game.h"
#include <iostream>
#include <stack>
#include <queue>
#include <utility>
#include <chrono>
#include <vector>
#include <iomanip>
#include <sstream>
#include <string>
#include <algorithm>

using namespace std;

// Save the current board state
void saveState(Board& board, BoardState& state)
{
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            Cell& cell = board.getCell(r, c);

            state.revealed[r][c] = cell.getIsRevealed();
            state.flagged[r][c] = cell.getIsFlagged();
            state.display[r][c] = board.getDisplayCell(r, c);
        }
    }
}

// Restore a previous board state
void restoreState(Board& board, const BoardState& state)
{
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            Cell& cell = board.getCell(r, c);

            cell.setIsRevealed(state.revealed[r][c]);
            cell.setIsFlagged(state.flagged[r][c]);

            board.setDisplayCell(r, c, state.display[r][c]);
        }
    }
}

// DFS using Stack
template<class Grid>
void performDFS(Grid& board, int row, int col, int size = 9)
{
    stack<pair<int, int>> cellStack;
    cellStack.push({ row, col });

    while (!cellStack.empty())
    {
        pair<int, int> current = cellStack.top();
        cellStack.pop();

        int currentRow = current.first;
        int currentCol = current.second;

        if (currentRow < 0 || currentRow >= size ||
            currentCol < 0 || currentCol >= size)
            continue;

        Cell& cell = board.getCell(currentRow, currentCol);

        if (cell.getIsRevealed() ||
            cell.getIsFlagged() ||
            cell.getHasMine())
            continue;

        cell.setIsRevealed(true);

        char number;

        if (cell.getAdjacentMines() == 0)
            number = '.';
        else
            number = static_cast<char>('0' + cell.getAdjacentMines());

        board.setDisplayCell(currentRow, currentCol, number);

        if (cell.getAdjacentMines() == 0)
        {
            for (int i = -1; i <= 1; i++)
            {
                for (int j = -1; j <= 1; j++)
                {
                    if (i == 0 && j == 0)
                        continue;

                    int newRow = currentRow + i;
                    int newCol = currentCol + j;

                    if (newRow >= 0 && newRow < size &&
                        newCol >= 0 && newCol < size)
                    {
                        cellStack.push({ newRow, newCol });
                    }
                }
            }
        }
    }
}

// BFS using Queue
template<class Grid>
void performBFS(Grid& board, int row, int col, int size = 9)
{
    queue<pair<int, int>> cellQueue;
    cellQueue.push({ row, col });

    while (!cellQueue.empty())
    {
        pair<int, int> current = cellQueue.front();
        cellQueue.pop();

        int currentRow = current.first;
        int currentCol = current.second;

        if (currentRow < 0 || currentRow >= size ||
            currentCol < 0 || currentCol >= size)
            continue;

        Cell& cell = board.getCell(currentRow, currentCol);

        if (cell.getIsRevealed() ||
            cell.getIsFlagged() ||
            cell.getHasMine())
            continue;

        cell.setIsRevealed(true);

        char number;

        if (cell.getAdjacentMines() == 0)
            number = '.';
        else
            number = static_cast<char>('0' + cell.getAdjacentMines());

        board.setDisplayCell(currentRow, currentCol, number);

        if (cell.getAdjacentMines() == 0)
        {
            for (int i = -1; i <= 1; i++)
            {
                for (int j = -1; j <= 1; j++)
                {
                    if (i == 0 && j == 0)
                        continue;

                    int newRow = currentRow + i;
                    int newCol = currentCol + j;

                    if (newRow >= 0 && newRow < size &&
                        newCol >= 0 && newCol < size)
                    {
                        cellQueue.push({ newRow, newCol });
                    }
                }
            }
        }
    }
}

// Find a safe starting cell for comparison
bool findBenchmarkStart(Board& board, int& startRow, int& startCol)
{
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            Cell& cell = board.getCell(r, c);

            if (!cell.getHasMine() &&
                !cell.getIsRevealed() &&
                !cell.getIsFlagged() &&
                cell.getAdjacentMines() == 0)
            {
                startRow = r;
                startCol = c;
                return true;
            }
        }
    }

    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            Cell& cell = board.getCell(r, c);

            if (!cell.getHasMine() &&
                !cell.getIsRevealed() &&
                !cell.getIsFlagged())
            {
                startRow = r;
                startCol = c;
                return true;
            }
        }
    }

    return false;
}

// Compare DFS and BFS performance
void compareTraversalPerformance(Board& originalBoard)
{
    const int TEST_RUNS = 1000;

    int startRow = 0;
    int startCol = 0;

    if (!findBenchmarkStart(originalBoard, startRow, startCol))
    {
        cout << "\nCould not find a safe cell for comparison.\n";
        return;
    }

    vector<Board> dfsBoards;
    vector<Board> bfsBoards;

    dfsBoards.reserve(TEST_RUNS);
    bfsBoards.reserve(TEST_RUNS);

    for (int i = 0; i < TEST_RUNS; i++)
    {
        dfsBoards.push_back(originalBoard);
        bfsBoards.push_back(originalBoard);
    }

    auto dfsStart = chrono::steady_clock::now();

    for (int i = 0; i < TEST_RUNS; i++)
        performDFS(dfsBoards[i], startRow, startCol);

    auto dfsEnd = chrono::steady_clock::now();

    auto bfsStart = chrono::steady_clock::now();

    for (int i = 0; i < TEST_RUNS; i++)
        performBFS(bfsBoards[i], startRow, startCol);

    auto bfsEnd = chrono::steady_clock::now();

    double dfsTime =
        chrono::duration<double, micro>(dfsEnd - dfsStart).count();

    double bfsTime =
        chrono::duration<double, micro>(bfsEnd - bfsStart).count();

    cout << "\n===== DFS AND BFS PERFORMANCE COMPARISON =====\n";
    cout << "Test runs: " << TEST_RUNS << endl;
    cout << "Starting cell: (" << startRow << ", " << startCol << ")\n";

    cout << fixed << setprecision(4);

    cout << "Average DFS time: "
        << dfsTime / TEST_RUNS << " microseconds\n";

    cout << "Average BFS time: "
        << bfsTime / TEST_RUNS << " microseconds\n";

    cout << "Both algorithms used the same starting board states.\n";
    cout << "Actual timings may vary between computers and runs.\n";
}

// Configurable experimental board; does not change the playable board.
class BenchmarkGrid
{
    int size;
    vector<Cell> cells;
    vector<char> display;
public:
    explicit BenchmarkGrid(int n) : size(n), cells(n* n), display(n* n, '#')
    {
        // Controlled sparse layout: one mine in the opposite corner.
        cells.back().setHasMine(true);
        cells.back().setAdjacentMines(-1);
        cells[(n - 2) * n + n - 2].setAdjacentMines(1);
        cells[(n - 2) * n + n - 1].setAdjacentMines(1);
        cells[(n - 1) * n + n - 2].setAdjacentMines(1);
    }
    Cell& getCell(int r, int c) { return cells[r * size + c]; }
    void setDisplayCell(int r, int c, char value) { display[r * size + c] = value; }
    bool sameResult(const BenchmarkGrid& other) const { return display == other.display; }
    int revealedCount() const
    {
        return static_cast<int>(count_if(display.begin(), display.end(),
            [](char ch) { return ch != '#'; }));
    }
};

void compareLargeGrids()
{
    cout << "\n===== LARGE GRID CASCADE EXPERIMENT =====\n";
    cout << "One corner mine; identical layouts; start (0, 0).\n";
    const int sizes[] = { 100, 500, 1000 };
    const int runs = 3;
    for (int n : sizes)
    {
        double dfsTime = 0, bfsTime = 0;
        bool valid = true;
        for (int i = 0; i < runs; i++)
        {
            BenchmarkGrid dfs(n), bfs(n);
            auto timeDFS = [&]() {
                auto start = chrono::steady_clock::now();
                performDFS(dfs, 0, 0, n);
                dfsTime += chrono::duration<double, milli>(chrono::steady_clock::now() - start).count();
                };
            auto timeBFS = [&]() {
                auto start = chrono::steady_clock::now();
                performBFS(bfs, 0, 0, n);
                bfsTime += chrono::duration<double, milli>(chrono::steady_clock::now() - start).count();
                };
            // Alternate execution order to reduce order bias.
            if (i % 2 == 0) { timeDFS(); timeBFS(); }
            else { timeBFS(); timeDFS(); }
            valid = valid && dfs.sameResult(bfs) && dfs.revealedCount() == n * n - 1;
        }
        cout << n << "x" << n << " | DFS: " << dfsTime / runs
            << " ms | BFS: " << bfsTime / runs << " ms | Check: "
            << (valid ? "PASS" : "FAIL") << endl;
    }
}

// Display menu
void Game::showMenu()
{
    cout << "\n===== MINESWEEPER =====\n";
    cout << "r row col = Reveal\n";
    cout << "f row col = Flag\n";
    cout << "u = Undo (maximum 3 times)\n";
    cout << "q = Quit\n";
}

// Display board
void Game::displayBoard()
{
    int flags = 0, safe = 0;
    for (int r = 0; r < 9; r++)
        for (int c = 0; c < 9; c++)
        {
            Cell& cell = board.getCell(r, c);
            if (cell.getIsFlagged()) flags++;
            if (cell.getIsRevealed() && !cell.getHasMine()) safe++;
        }
    cout << "\nEstimated mines left: " << 10 - flags
        << " | Undos left: " << 3 - undoCount
        << " | Safe cells: " << safe << "/71\n";
    cout << "\n   ";

    for (int col = 0; col < 9; col++)
        cout << col << " ";

    cout << endl;

    for (int row = 0; row < 9; row++)
    {
        cout << row << "  ";

        for (int col = 0; col < 9; col++)
            cout << board.getDisplayCell(row, col) << " ";

        cout << endl;
    }
}

// Reveal using DFS
void Game::revealDFS(int row, int col)
{
    performDFS(board, row, col);
}

// Process commands
bool Game::processCommand()
{
    char command;
    int row, col;

    cout << "\nEnter command: ";
    string line;
    if (!getline(cin, line))
        return false;
    istringstream input(line);
    string extra;
    if (!(input >> command))
        return true;
    if (command == 'r' || command == 'f')
    {
        if (!(input >> row >> col) || (input >> extra))
        {
            cout << "Invalid input! Use r row col or f row col.\n";
            return true;
        }
    }
    else if (input >> extra)
    {
        cout << "Invalid command format!\n";
        return true;
    }

    // REVEAL
    if (command == 'r')
    {

        if (row < 0 || row >= 9 || col < 0 || col >= 9)
        {
            cout << "Invalid position!\n";
            return true;
        }

        Cell& cell = board.getCell(row, col);

        if (cell.getIsRevealed())
        {
            cout << "Cell is already revealed!\n";
        }
        else if (cell.getIsFlagged())
        {
            cout << "Remove the flag before revealing!\n";
        }
        else if (cell.getHasMine())
        {
            cout << "\nBOOM! You found a mine!\n";
            cout << "GAME OVER!\n";

            for (int r = 0; r < 9; r++)
            {
                for (int c = 0; c < 9; c++)
                {
                    Cell& currentCell = board.getCell(r, c);

                    if (currentCell.getHasMine())
                        board.setDisplayCell(r, c, '*');
                }
            }

            displayBoard();
            return false;
        }
        else
        {
            BoardState state;
            saveState(board, state);

            if (history.size() == 3)
                history.pop_front();

            history.push_back(state);

            revealDFS(row, col);

            cout << "Cell revealed successfully!\n";

            int revealedCount = 0;

            for (int r = 0; r < 9; r++)
            {
                for (int c = 0; c < 9; c++)
                {
                    Cell& currentCell = board.getCell(r, c);

                    if (currentCell.getIsRevealed() &&
                        !currentCell.getHasMine())
                    {
                        revealedCount++;
                    }
                }
            }

            if (revealedCount == 71)
            {
                cout << "\nCONGRATULATIONS!\n";
                cout << "YOU WIN!\n";

                displayBoard();
                return false;
            }
        }
    }

    // FLAG
    else if (command == 'f')
    {

        if (row < 0 || row >= 9 || col < 0 || col >= 9)
        {
            cout << "Invalid position!\n";
            return true;
        }

        Cell& cell = board.getCell(row, col);

        if (cell.getIsRevealed())
        {
            cout << "Cannot flag a revealed cell!\n";
        }
        else
        {
            BoardState state;
            saveState(board, state);

            if (history.size() == 3)
                history.pop_front();

            history.push_back(state);

            bool newFlag = !cell.getIsFlagged();
            cell.setIsFlagged(newFlag);

            if (newFlag)
            {
                board.setDisplayCell(row, col, 'F');
                cout << "Cell flagged!\n";
            }
            else
            {
                board.setDisplayCell(row, col, '#');
                cout << "Flag removed!\n";
            }
        }
    }

    // UNDO
    else if (command == 'u')
    {
        if (undoCount >= 3)
        {
            cout << "Undo limit reached! You can only undo 3 times per game.\n";
        }
        else if (history.empty())
        {
            cout << "Nothing to undo!\n";
        }
        else
        {
            restoreState(board, history.back());
            history.pop_back();

            undoCount++;

            cout << "Previous move restored successfully!\n";
            cout << "Undos used: " << undoCount << "/3\n";
        }
    }

    // QUIT
    else if (command == 'q')
    {
        cout << "Game ended!\n";
        return false;
    }

    else
    {
        cout << "Invalid command!\n";
    }

    return true;
}

// Start game
void Game::run()
{
    history.clear();
    undoCount = 0;

    compareTraversalPerformance(board);
    compareLargeGrids();

    displayBoard();

    while (true)
    {
        showMenu();

        if (!processCommand())
            break;

        displayBoard();
    }

    cout << "\nThanks for playing!\n";
}
