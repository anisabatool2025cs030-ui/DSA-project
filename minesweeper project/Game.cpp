#include "Game.h" //includes the game header file to the cpp file
#include <iostream>
using namespace std;

void Game::showMenu()// we declared the function in game.h and used it in main.Tells the shoeMenu belongs to game.This is called separating declaration and implementation.
{
    cout << "\n===== MINESWEEPER =====\n";
    cout << "r row col = Reveal\n";
    cout << "f row col = Flag\n";
    cout << "u = Undo\n";
    cout << "q = Quit\n";
}

void Game::processCommand()
{
    char command;
    int row, col;

    cout << "\nEnter command: ";
    cin >> command;

    if (command == 'r')
    {
        cin >> row >> col;

        cout << "Reveal requested at "
             << row << ", " << col << endl;
    }
    else if (command == 'f')
    {
        cin >> row >> col;

        cout << "Flag requested at "
             << row << ", " << col << endl;
    }
    else if (command == 'u')
    {
        cout << "Undo requested!\n";
    }
    else if (command == 'q')
    {
        cout << "Game ended!\n";
    }
    else
    {
        cout << "Invalid command!\n";
    }
}

void Game::run()
{
    char command;

    do
    {
        showMenu();

        cout << "\nEnter command: ";
        cin >> command;

        if (command == 'r')
        {
            int row, col;
            cin >> row >> col;

            cout << "Reveal requested at "
                 << row << ", " << col << endl;
        }
        else if (command == 'f')
        {
            int row, col;
            cin >> row >> col;

            cout << "Flag requested at "
                 << row << ", " << col << endl;
        }
        else if (command == 'u')
        {
            cout << "Undo requested!\n";
        }
        else if (command != 'q')
        {
            cout << "Invalid command!\n";
        }

    } while (command != 'q');

    cout << "Thanks for playing!\n";
}