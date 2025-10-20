//============================================================
// Project: AI Maze Pathfinder - Final Version with Effects
// Author: Mpho Mogase
// Module: CMPG121 - Object-Oriented Programming
// Description:
//   Text-based AI maze solver with recursion, backtracking,
//   smooth animation, colored output, file I/O, structs, pointers,
//   step counter, automatic maze selection, replay, menu system,
//   and event-based side effects.
//============================================================

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <thread>
#include <chrono>
#include <limits>
using namespace std;

//======================== Structs =========================
struct Position {
    int row;
    int col;
};

//======================== Function Prototypes =========================
bool loadMaze(const string& filename, vector<string>& maze, Position& start, Position& end);
void displayMaze(const vector<string>& maze, Position current);
bool solveMaze(vector<string>& maze, int row, int col, int delay, int& steps);
bool isValidMove(const vector<string>& maze, int row, int col);
int selectAnimationSpeed();
string selectMazeFile();
void displayInstructions();
int displayMenu();
void displayWelcome();
void displayGoodbye();
void normalMoveEffect();
void deadEndEffect();
void exitEffect();

//======================== Main =========================
int main() {
    displayWelcome();
    bool exitProgram = false;

    while (!exitProgram) {
        int menuChoice = displayMenu();
        switch (menuChoice) {
            case 1: { // Solve a maze
                string filename = selectMazeFile();
                if (filename.empty()) break; // No files found

                vector<string> maze;
                Position start, end;

                if (!loadMaze(filename, maze, start, end)) {
                    cout << "Error loading maze.\n";
                    break;
                }

                int delay = selectAnimationSpeed();
                int steps = 0;
                cout << "\nSolving maze...\n";
                if (solveMaze(maze, start.row, start.col, delay, steps)) {
                    cout << "\033[1;32mMaze solved!\033[0m\n";
                    cout << "Total steps taken: " << steps << endl;
                } else {
                    cout << "\033[1;31mNo solution found.\033[0m\n";
                    cout << "Total steps attempted: " << steps << endl;
                }

                // Ask user if they want to replay
                char replay;
                cout << "\nDo you want to solve another maze? (y/n): ";
                cin >> replay;
                if (replay == 'n' || replay == 'N') {
                    exitProgram = true;
                    displayGoodbye();
                }
                break;
            }
            case 2: // Instructions
                displayInstructions();
                break;
            case 3: // Exit
                exitProgram = true;
                displayGoodbye();
                break;
        }
    }
    return 0;
}

//======================== Function Implementations =========================

// WELCOME MESSAGE (graphic removed)
void displayWelcome() {
    cout << "\n==================================================\n";
    cout << "   Welcome to the AI Maze Pathfinder!\n";
    cout << "==================================================\n";
}

// GOODBYE GRAPHIC (kept)
void displayGoodbye() {
    cout << R"(
==================================================

 Thank you for using AI Maze Pathfinder!

==================================================
 (\_._/)
 ( o_o )  < Goodbye from the AI!
  (")(")
)" << endl;
}

// NORMAL MOVE EFFECT
void normalMoveEffect() {
    cout << "\033[0;36mAI is moving...\033[0m\n"; // cyan
}

// DEAD END EFFECT
void deadEndEffect() {
    cout << "\033[1;31mOops! Dead end, backtracking...\033[0m\n"; // bright red
    cout << R"(
     ___
    |   |
    | X |
    |___|
)" << endl;
}

// EXIT EFFECT (graphic removed)
void exitEffect() {
    cout << "\033[1;32mAI reached the exit! Congratulations!\033[0m\n"; // green only
}

// MENU DISPLAY
int displayMenu() {
    int choice;
    cout << "\n\033[1;36m=== AI Maze Pathfinder Menu ===\033[0m\n";
    cout << "1. Solve a Maze\n";
    cout << "2. Instructions\n";
    cout << "3. Exit\n";
    cout << "Enter your choice: ";
    while (!(cin >> choice) || choice < 1 || choice > 3) {
        cout << "Invalid input. Enter 1, 2, or 3: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return choice;
}

// INSTRUCTIONS DISPLAY
void displayInstructions() {
    cout << "\n\033[1;33m=== Instructions ===\033[0m\n";
    cout << "1. Select a maze from the available files.\n";
    cout << "2. Choose the animation speed (Slow, Medium, Fast).\n";
    cout << "3. The AI (@) will navigate from Start (S) to End (E).\n";
    cout << "4. The path (*) shows all steps taken.\n";
    cout << "5. Backtracking paths are cleared to '.' for realistic animation.\n";
    cout << "6. After finishing, you can replay or return to menu.\n";
}

// FILE I/O & VALIDATION
bool loadMaze(const string& filename, vector<string>& maze, Position& start, Position& end) {
    ifstream file(filename);
    if (!file) {
        cout << "Error: File not found.\n";
        return false;
    }

    maze.clear();
    string line;
    int rowNum = 0;
    int startCount = 0, endCount = 0;

    while (getline(file, line)) {
        for (int col = 0; col < line.size(); col++) {
            char c = line[col];
            if (c != '#' && c != '.' && c != 'S' && c != 'E') {
                cout << "Error: Invalid character '" << c << "' in maze.\n";
                return false;
            }
            if (c == 'S') { start = {rowNum, col}; startCount++; }
            if (c == 'E') { end = {rowNum, col}; endCount++; }
        }
        maze.push_back(line);
        rowNum++;
    }

    if (startCount != 1 || endCount != 1) {
        cout << "Error: Maze must have exactly one start 'S' and one end 'E'.\n";
        return false;
    }

    return true;
}

// DISPLAY MAZE WITH CURRENT AI POSITION
void displayMaze(const vector<string>& maze, Position current) {
    for (int r = 0; r < maze.size(); r++) {
        for (int c = 0; c < maze[r].size(); c++) {
            if (r == current.row && c == current.col) {
                cout << "\033[1;36m@\033[0m"; // Current AI position
            } else {
                switch (maze[r][c]) {
                    case '#': cout << "\033[1;37m#\033[0m"; break;
                    case '.': cout << "\033[0;37m.\033[0m"; break;
                    case '*': cout << "\033[1;33m*\033[0m"; break;
                    case 'S': cout << "\033[1;32mS\033[0m"; break;
                    case 'E': cout << "\033[1;31mE\033[0m"; break;
                    default: cout << maze[r][c];
                }
            }
        }
        cout << endl;
    }
}

// VALID MOVE CHECK
bool isValidMove(const vector<string>& maze, int row, int col) {
    return row >= 0 && row < maze.size() && col >= 0 && col < maze[0].size()
           && (maze[row][col] == '.' || maze[row][col] == 'E');
}

// RECURSION & BACKTRACKING WITH EFFECTS
bool solveMaze(vector<string>& maze, int row, int col, int delay, int& steps) {
    if (maze[row][col] == 'E') {
        steps++;
        system("cls");
        displayMaze(maze, {row, col});
        exitEffect();  // AI reached exit
        this_thread::sleep_for(chrono::milliseconds(delay + 500));
        return true;
    }

    if (maze[row][col] != 'S') {
        maze[row][col] = '*';
        steps++;
        normalMoveEffect();  // moving normally
    }

    system("cls");
    displayMaze(maze, {row, col});
    cout << "\nSteps taken: " << steps << endl;
    this_thread::sleep_for(chrono::milliseconds(delay));

    int dRow[] = {-1, 0, 1, 0};
    int dCol[] = {0, 1, 0, -1};

    for (int i = 0; i < 4; i++) {
        int newRow = row + dRow[i];
        int newCol = col + dCol[i];

        if (isValidMove(maze, newRow, newCol)) {
            if (solveMaze(maze, newRow, newCol, delay, steps)) {
                return true;
            }
        }
    }

    // Backtracking
    if (maze[row][col] != 'S' && maze[row][col] != 'E') {
        maze[row][col] = '.';
        steps++;
        deadEndEffect();  // AI hit dead end
        this_thread::sleep_for(chrono::milliseconds(delay));
    }

    return false;
}

// ANIMATION SPEED SELECTION
int selectAnimationSpeed() {
    int choice;
    cout << "\nSelect Animation Speed:\n";
    cout << "1. Slow\n2. Medium\n3. Fast\nChoice: ";
    while (!(cin >> choice) || choice < 1 || choice > 3) {
        cout << "Invalid input. Enter 1, 2, or 3: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    switch (choice) {
        case 1: return 500;
        case 2: return 200;
        case 3: return 50;
        default: return 200;
    }
}

// MAZE FILE SELECTION (HARD-CODED)
string selectMazeFile() {
    vector<string> mazeFiles = {"mazes/maze1.txt", "mazes/maze2.txt", "mazes/maze3.txt"};
    cout << "\nAvailable Mazes:\n";
    for (int i = 0; i < mazeFiles.size(); i++)
        cout << i + 1 << ". " << mazeFiles[i].substr(6) << endl;

    int choice;
    cout << "Select a maze (1-" << mazeFiles.size() << "): ";
    while (!(cin >> choice) || choice < 1 || choice > mazeFiles.size()) {
        cout << "Invalid input. Enter a number between 1 and " << mazeFiles.size() << ": ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return mazeFiles[choice - 1];
}
