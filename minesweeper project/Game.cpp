#include "Game.h"//include header
#include <iostream>
#include <stack>//for dfs traversal
#include <queue>//for bfs traversal
#include <utility> //store row and col together
#include <chrono>//measure execution time works like clock 
#include <vector>//benchmark boards and large grid
#include <iomanip>//format timing reuslt->setprcision
#include <sstream>//validate the complete player commands
#include <string>//store input text
#include <algorithm>//Count revealed experimental cells->count_if

using namespace std;

// Save the current board state
void saveState(Board& board, BoardState& state)//reciives the existing board by  & the snapshot object both  by reference
{
    for (int r = 0; r < 9; r++)//visit 81 cells
    {
        for (int c = 0; c < 9; c++)
        {
            Cell& cell = board.getCell(r, c);//cells at current cordinate

            state.revealed[r][c] = cell.getIsRevealed();//Copies the cell's reveal status into the snapshot
            state.flagged[r][c] = cell.getIsFlagged();//copies flag status
            state.display[r][c] = board.getDisplayCell(r, c);//copies visivle charachter
        }
    }
}

// Restore a previous board state
void restoreState(Board& board, const BoardState& state)//here const means we can't modify the saved snapshot
{
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            Cell& cell = board.getCell(r, c);

            cell.setIsRevealed(state.revealed[r][c]);//Reads the old reveal status and sets it back into the actual cell
            cell.setIsFlagged(state.flagged[r][c]);//Restores the old flag status

            board.setDisplayCell(r, c, state.display[r][c]);//Restores the old displayed character
        }
    }
}

// DFS using Stack
template<class Grid>  //used template rather than dfs twice 
void performDFS(Grid& board, int row, int col, int size = 9)
{
    stack<pair<int, int>> cellStack;//creates a stack
    cellStack.push({ row, col });//inserting into the stack

    while (!cellStack.empty())//no remaining elements 
    {
        pair<int, int> current = cellStack.top();//store top stack coordinates in current
        cellStack.pop();//removes from the cell
        
        //seprate the coordiante into row and col
        int currentRow = current.first; 
        int currentCol = current.second;

        //check the boundaries
        if (currentRow < 0 || currentRow >= size ||
            currentCol < 0 || currentCol >= size)
            continue;

        Cell& cell = board.getCell(currentRow, currentCol);//ontain the actual cell

        //if these conditon are true the  cell shouldn't be revealed & skip unsuitable cells
        if (cell.getIsRevealed() ||cell.getIsFlagged() cell.getHasMine())
            continue;

        cell.setIsRevealed(true);//make the  cell in interanal board revelaed 

        char number; //display the number

        if (cell.getAdjacentMines() == 0)//check the zero if no mine arround show .
            number = '.';
        else//do adjustment part
            number = static_cast<char>('0' + cell.getAdjacentMines());// static_cast<char> converts the numerical code into charchter

        board.setDisplayCell(currentRow, currentCol, number);//shows them into player visible board
        //At this point, both the internal reveal status and visible character have been updated.

        if (cell.getAdjacentMines() == 0)//cascade 
        {
            for (int i = -1; i <= 1; i++)
            {
                for (int j = -1; j <= 1; j++)
                {
                    if (i == 0 && j == 0)
                        continue;

                    //calculate the cordinates
                    int newRow = currentRow + i;
                    int newCol = currentCol + j;

                    //ensure coordinates exist within the board
                    if (newRow >= 0 && newRow < size &&
                        newCol >= 0 && newCol < size)
                    {
                        cellStack.push({ newRow, newCol });//add coordiantes to the stack
                    }
                }
            }
        }//dfs stop when stack become empty
    }
}

//                                BFS USING QUEUE

template<class Grid>
void performBFS(Grid& board, int row, int col, int size = 9)
{
    queue<pair<int, int>> cellQueue; //create queue that stores coordinate pairs
    cellQueue.push({ row, col }); //insert (r,c) coordinate at the rear

    while (!cellQueue.empty())
    {
        pair<int, int> current = cellQueue.front(); //read earliest pending coordinate
        cellQueue.pop(); //removes the front coordinate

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


//                   FIND A SAFE STARTING CELL FOR COMPARISON
// TO COMPARE DFS & BFS BY STARTING THEM AT THE SAME SAFE CELLS
// ZERO CELL PREFERED BCOZ IT CAN PRODUCE A CASCADE

bool findBenchmarkStart(Board& board, int& startRow, int& startCol)
//int& startrow n int& startcol allow the func to update the original variable in calling func.
{
    for (int r = 0; r < 9; r++)
    {
        for (int c = 0; c < 9; c++)
        {
            Cell& cell = board.getCell(r, c);

            if (!cell.getHasMine() &&         //all 4 condition must satisfy
                !cell.getIsRevealed() &&     //cell must be safe,hidden,unflagged n have 0 neighboring mines.
                !cell.getIsFlagged() &&     
                cell.getAdjacentMines() == 0)
            {
                startRow = r;    //save the founded coordinate 
                startCol = c;

                return true;     //tells caller,search succeeded n exits the func.
            }
        }
    }
    //two sets of nested loops
    for (int r = 0; r < 9; r++)      //this search tries to find zero cell.
    {                               //if no zero exists
        for (int c = 0; c < 9; c++) //the 2nd serach accepts any eligible safe cell,including numbered cells.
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

    return false;  //if neither search succeeded means no suitable starting position was found.
}


//                            COMPARE DDFS AND BFS PERFORMANCE 

void compareTraversalPerformance(Board& originalBoard)
{
    const int TEST_RUNS = 1000;  //algorithm 1000 times 

    int startRow = 0;  //create variable to store the starting coordinates
    int startCol = 0;  //same

    if (!findBenchmarkStart(originalBoard, startRow, startCol)) //calls the func 
        //if it returns false,NOT makes condition true
    {
        cout << "\nCould not find a safe cell for comparison.\n";
        return;
    }
    //VECTORS 
    vector<Board> dfsBoards;
    vector<Board> bfsBoards;
    //two vectors capable of storing complete board obj

    //RESERVE SPACE
    dfsBoards.reserve(TEST_RUNS);
    bfsBoards.reserve(TEST_RUNS);
    //request enough storage capacity for 1000 board obj in each vector.
    //reserve() does not actually insert 1000 obj

    //creates 1000 identical starting board copies for DFS n another 1000 for BFS
    //reason: bcoz revealing cells cahnges a board.
    for (int i = 0; i < TEST_RUNS; i++)
    {
        dfsBoards.push_back(originalBoard);
        bfsBoards.push_back(originalBoard);
    }

    //MEASURING STARTING TIMES
    auto dfsStart = chrono::steady_clock::now();
    //chrono is the c++ timing library
    //steady-clock::now() obtains a time point 
    //auto allows the compiler to determine its type automatically


    //RUN DFS
    //excute dfs once a each independent copy
    for (int i = 0; i < TEST_RUNS; i++)
        performDFS(dfsBoards[i], startRow, startCol);

    auto dfsEnd = chrono::steady_clock::now(); //record the finishing times(recors the time after all 1000 dfs executions.

    auto bfsStart = chrono::steady_clock::now();//same

    for (int i = 0; i < TEST_RUNS; i++)
        performBFS(bfsBoards[i], startRow, startCol);

    auto bfsEnd = chrono::steady_clock::now();

    //CALCULATE TOTAL EXECUTION TIME
    double dfsTime =
        chrono::duration<double, micro>(dfsEnd - dfsStart).count();
    //dfsEnd - dfsStart give elapsed duration
    //double allows fractional numerical result
    //micro expresses the duration in microsec
    double bfsTime =
        chrono::duration<double, micro>(bfsEnd - bfsStart).count();

    cout << "\n===== DFS AND BFS PERFORMANCE COMPARISON =====\n";
    cout << "Test runs: " << TEST_RUNS << endl;
    cout << "Starting cell: (" << startRow << ", " << startCol << ")\n";

    cout << fixed << setprecision(4);  //display floating-points n it affects the output apperance 

    cout << "Average DFS time: "
        << dfsTime / TEST_RUNS << " microseconds\n";
    //dfsTime/TEST_RUNS divides total execution time by 1000
    cout << "Average BFS time: "
        << bfsTime / TEST_RUNS << " microseconds\n";

    cout << "Both algorithms used the same starting board states.\n";
    cout << "Actual timings may vary between computers and runs.\n";
}


//           Configurable experimental board; does not change the playable board.
class BenchmarkGrid
{
    int size;   //stores requested board dimension
    vector<Cell> cells;   //stores internal cell obj in dynamic storage
    vector<char> display; //stores the visible char
public:
    explicit BenchmarkGrid(int n) //recieves the requested dimension
        : size(n), //store requested info
        cells(n* n),//create n^2 cell obj
        display(n* n, '#')//create n^2 hidden display char
    {
        // Controlled sparse layout: one mine in the opposite corner.
        cells.back().setHasMine(true);//backs return the last vector element
        cells.back().setAdjacentMines(-1); //represtns bottom-right cell

        //these statements give a count of 1 to the three cells surrounding our corner mine. 
        cells[(n - 2) * n + n - 2].setAdjacentMines(1);
        cells[(n - 2) * n + n - 1].setAdjacentMines(1);
        cells[(n - 1) * n + n - 2].setAdjacentMines(1);
    }
    Cell& getCell(int r, int c) { return cells[r * size + c]; }//our DFS and BFS functions need to access and modify cells
    void setDisplayCell(int r, int c, char value) { display[r * size + c] = value; }//This changes the visible character at the specified position
    bool sameResult(const BenchmarkGrid& other) const { return display == other.display; }//checks whether DFS and BFS produced identical display boards
    
    //lambda function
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
    const int sizes[] = { 100, 500, 1000 };//Creates a one-dimensional array containing our three experimental dimensions
    const int runs = 3;//Each experimental dimension is tested three times per algorithm
    for (int n : sizes)//tange based loop -> automatically assigns each value in the array n
    {
        double dfsTime = 0, bfsTime = 0;//Creates two variables to accumulate the measured execution times
        bool valid = true;//assume that the correctness checks will pass
        for (int i = 0; i < runs; i++)//repeat experiment three times
        {
            BenchmarkGrid dfs(n), bfs(n);//two independent experimental boards with identical mine layouts
            auto timeDFS = [&]() {
                auto start = chrono::steady_clock::now();//record the start time
                performDFS(dfs, 0, 0, n);//Runs DFS from the upper-left corner of the experimental board
                dfsTime += chrono::duration<double, milli>(chrono::steady_clock::now() - start).count();
                };
            auto timeBFS = [&]() {
                auto start = chrono::steady_clock::now();
                performBFS(bfs, 0, 0, n);//run BFS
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
    int flags = 0, safe = 0;     //flag count flagged cells & safe counts the safe cells
    for (int r = 0; r < 9; r++)// visit all cells
        for (int c = 0; c < 9; c++)
        {
            Cell& cell = board.getCell(r, c);
            if (cell.getIsFlagged()) flags++;//If the cell is flagged, increment the flag counter
            if (cell.getIsRevealed() && !cell.getHasMine()) safe++;//count a cell if it is revealed AND does not contain a mine
        }
    cout << "\nEstimated mines left: " << 10 - flags
        << " | Undos left: " << 3 - undoCount
        << " | Safe cells: " << safe << "/71\n";
    cout << "\n   ";

    for (int col = 0; col < 9; col++) //Prints column labels from 0 through 8
        cout << col << " ";

    cout << endl;

    for (int row = 0; row < 9; row++)//isit each row
    {
        cout << row << "  ";

        for (int col = 0; col < 9; col++)
            cout << board.getDisplayCell(row, col) << " ";

        cout << endl;
    }
}

// Reveal using DFS
//why we used Because it connects the gameplay controller to our reusable DFS function
void Game::revealDFS(int row, int col)
{
    performDFS(board, row, col);
}

// Process commands
bool Game::processCommand()
{
    char command;//for cammand
    int row, col;//coordinates

    cout << "\nEnter command: ";
    string line;//create string variable
    if (!getline(cin, line))//reading the line fails, such as when the input stream closes, stop the game
        return false;
    istringstream input(line);//creates an input stream from the string
    string extra;//Creates a variable used to detect unwanted additional input
    if (!(input >> command))//Attempts to extract the command letter
        return true;
    //for checking invalid inputs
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
    if (command == 'r') //Executes the reveal branch only when the player enters r
    {

        if (row < 0 || row >= 9 || col < 0 || col >= 9)//Rejects invalid coordinates
        {
            cout << "Invalid position!\n";
            return true;
        }

        Cell& cell = board.getCell(row, col);//obtian the actual selected cell

        if (cell.getIsRevealed())//If true, display an appropriate message without changing the board
        {
            cout << "Cell is already revealed!\n";
        }
        else if (cell.getIsFlagged())//If true, the player must remove the flag first
        {
            cout << "Remove the flag before revealing!\n";
        }
        //losing condition
        else if (cell.getHasMine())
        {
            cout << "\nBOOM! You found a mine!\n";
            cout << "GAME OVER!\n";

            for (int r = 0; r < 9; r++)
            {
                for (int c = 0; c < 9; c++)
                {
                    Cell& currentCell = board.getCell(r, c);

                    if (currentCell.getHasMine())//display the actual mine *
                        board.setDisplayCell(r, c, '*');
                }
            }

            displayBoard();//prints the final boared 
            return false;//tells the loop to stop
        }
        //safe reveal
        else
        {
            BoardState state;//Creates a temporary snapshot object
            saveState(board, state);//Copies the previous board information into it

            if (history.size() == 3)//cjeck history capacity
                history.pop_front();//remove oldest snapshot

            history.push_back(state);//Adds the latest saved snapshot at the rear

            revealDFS(row, col);//undo must restore the state from before the move, not after it.

            cout << "Cell revealed successfully!\n";

            //winning condition
            int revealedCount = 0;//counte rfor revealed safe cell

            for (int r = 0; r < 9; r++)
            {
                for (int c = 0; c < 9; c++)
                {
                    Cell& currentCell = board.getCell(r, c);

                    if (currentCell.getIsRevealed() &&
                        !currentCell.getHasMine())//Checks both requirements for a revealed safe cell
                    {
                        revealedCount++;//increments
                    }
                }
            }

            if (revealedCount == 71)//check whether every cell is revealed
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

        if (row < 0 || row >= 9 || col < 0 || col >= 9)//check coordinates
        {
            cout << "Invalid position!\n";
            return true;
        }

        Cell& cell = board.getCell(row, col);

        if (cell.getIsRevealed())//A revealed cell cannot be flagged
        {
            cout << "Cannot flag a revealed cell!\n";
        }
        else
        {
            BoardState state;
            saveState(board, state);

            if (history.size() == 3)//check undos
                history.pop_front();

            history.push_back(state);

            bool newFlag = !cell.getIsFlagged();
            cell.setIsFlagged(newFlag);//Updates the internal Cell object

            if (newFlag)//If the new status is true, display F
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
        if (undoCount >= 3)//If the player has already performed three successful undos, reject the request
        {
            cout << "Undo limit reached! You can only undo 3 times per game.\n";
        }
        else if (history.empty())//check whether its empty
        {
            cout << "Nothing to undo!\n";
        }
        else
        {
            restoreState(board, history.back());//accesses the newest saved snapshot
            history.pop_back();//Removes that newest snapshot because we have already used it

            undoCount++;//record undos

            cout << "Previous move restored successfully!\n";
            cout << "Undos used: " << undoCount << "/3\n";
        }
    }

    // QUIT
    else if (command == 'q')//if command is q quite the game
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
    history.clear();//remove all existing snapshots from the dequeue
    undoCount = 0;

    compareTraversalPerformance(board);//Compares DFS and BFS on independent copies of the 9×9 playable board
    compareLargeGrids();//Performs experiments on the larger vector-based grids

    displayBoard();//Shows the initially hidden board and counters

    while (true)
    {
        showMenu();//dispaly commands

        if (!processCommand())
            break;

        displayBoard();//call function again
    }

    cout << "\nThanks for playing!\n";
}
