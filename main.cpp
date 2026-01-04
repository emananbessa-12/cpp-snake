#include <iostream>
#include <cstdlib>
#include <vector>
#include <unistd.h>
#include <thread>
#include <chrono>
using namespace std;

// Global game variables
bool gameOver;
const int width = 20;
const int height = 20;
int x, y, fruitX, fruitY, score;
vector<int> tailX, tailY; // Snake body coordinates stored as vectors
int nTail; // Current length of snake tail
enum eDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };
eDirection dir;

void Setup()
{
    gameOver = false;
    dir = STOP; // Snake starts stationary
    x = width / 2; // Center snake horizontally
    y = height / 2; // Center snake vertically
    fruitX = rand() % width; // Random fruit position
    fruitY = rand() % height;
    score = 0;
    nTail = 0; // Snake starts with no tail
}

void Draw()
{
    system("clear"); // Clear screen for animation effect
    
    // Draw top border
    for (int i = 0; i < width + 2; i++) 
        cout << "#";
    cout << endl;

    // Draw game area row by row
    for (int i = 0; i < height; i++) 
    {
        for (int j = 0; j < width + 2; j++)
        {
            if (j == 0 || j == width + 1) {
                cout << "#";  // Left and right walls
            }
            else if (i == y && j-1 == x) {
                cout << "O";  // Snake head
            }
            else if (i == fruitY && j-1 == fruitX) {
                cout << "F";  // Fruit to eat
            }
            else {
                bool printTail = false;
                // Check if current position contains snake body
                for (int k = 0; k < nTail; k++)
                {
                    if (tailX[k] == j-1 && tailY[k] == i)
                    {
                        cout << "o"; // Snake body segment
                        printTail = true;
                        break;
                    }
                }
                if (!printTail) {
                    cout << " ";  // Empty space
                }
            }
        }
        cout << endl;
    }

    // Draw bottom border
    for (int i = 0; i < width + 2; i++) 
        cout << "#";
    cout << endl;
    
    // Display game info
    cout << "Score: " << score << endl;
    cout << "Controls: w(up) a(left) s(down) d(right) x(quit)" << endl;
}

void Logic()
{
    // Store previous positions for tail movement
    int prevX = tailX.size() > 0 ? tailX[0] : x;
    int prevY = tailY.size() > 0 ? tailY[0] : y;
    int prev2X, prev2Y;
    
    // Move tail to follow head
    if (nTail > 0) {
        tailX[0] = x; // First tail segment follows head
        tailY[0] = y;
    }
    
    // Update each tail segment to follow the one in front
    for (int i = 1; i < nTail; i++)
    {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }

    // Move snake head based on current direction
    switch (dir)
    {
        case LEFT: x--; break;
        case RIGHT: x++; break;
        case UP: y--; break;
        case DOWN: y++; break;
        default: break; // STOP - don't move
    }

    // Check for wall collision
    if (x < 0 || x >= width || y < 0 || y >= height)
        gameOver = true;

    // Check for self collision (snake hitting its own tail)
    for (int i = 0; i < nTail; i++)
    {
        if (tailX[i] == x && tailY[i] == y)
            gameOver = true;
    }

    // Check for fruit collision
    if (x == fruitX && y == fruitY)
    {
        score += 10; // Increase score
        fruitX = rand() % width; // Generate new fruit
        fruitY = rand() % height;
        nTail++; // Grow snake by one segment
        tailX.push_back(0); // Add new tail segment
        tailY.push_back(0);
    }
}

void Input()
{
    // Simple input system - type direction and press Enter
    cout << "Quick! Enter move (or just press Enter to continue): ";
    string input;
    getline(cin, input);
    
    if (!input.empty()) {
        char key = input[0];
        switch (key)
        {
            case 'a': dir = LEFT; break;
            case 'd': dir = RIGHT; break;
            case 'w': dir = UP; break;
            case 's': dir = DOWN; break;
            case 'x': gameOver = true; break; // Quit game
        }
    }
}

int main()
{
    cout << "Starting Snake Game..." << endl;
    cout << "Type 'w', 'a', 's', 'd' and press Enter quickly!" << endl;
    cout << "Press Enter to start...";
    cin.get();
    
    Setup(); // Initialize game
    
    // Main game loop
    while (!gameOver) 
    {
        Draw();   // Display current game state
        Input();  // Get player input
        Logic();  // Update game logic
        this_thread::sleep_for(chrono::milliseconds(500)); // Game speed
    }
    
    cout << "Game Over! Final Score: " << score << endl;
    return 0;
}