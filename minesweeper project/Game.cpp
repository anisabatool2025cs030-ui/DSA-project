
#include "Game.h"
#include <iostream>
using namespace std;

void Game::showMenu()
{
    cout << "\n===== MINESWEEPER =====\n";
    cout << "r row col = Reveal\n";
    cout << "f row col = Flag\n";
    cout << "u = Undo\n";
    cout << "q = Quit\n";
}

// Display the player's board
void Game::displayBoard()
{
    cout << "\n   ";

    for (int col = 0; col < 9; col++)
    {
        cout << col << " ";
    }

    cout << endl;

    for (int row = 0; row < 9; row++)
    {
        cout << row << "  ";

        for (int col = 0; col < 9; col++)
        {
            cout << board.getDisplayCell(row, col) << " ";
        }

        cout << endl;
    }
}

// Read and process player commands
bool Game::processCommand()
{
    char command;
    int row, col;

    cout << "\nEnter command: ";
    cin >> command;

    if (command == 'r')
    {
        cin >> row >> col;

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
        else
        {
            cell.setIsRevealed(true);

            if (cell.getHasMine())
            {
                board.setDisplayCell(row, col, '*');
                cout << "BOOM! You found a mine!\n";
            }
            else
            {
                char number = '0' + cell.getAdjacentMines();

                board.setDisplayCell(row, col, number);
                cout << "Cell revealed successfully!\n";
            }
        }
    }
    else if (command == 'f')
    {
        cin >> row >> col;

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
    else if (command == 'u')
    {
        cout << "Undo is not implemented yet!\n";
    }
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

// Start the game
void Game::run()
{
    displayBoard();

    while (true)
    {
        showMenu();

        if (!processCommand())
        {
            break;
        }

        displayBoard();
    }

    cout << "Thanks for playing!\n";
}

