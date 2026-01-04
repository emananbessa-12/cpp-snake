#include <iostream>
using namespace std;

// global var's
bool gameOver;
const int width = 20;
const int height = 20;
int x, y, fruitX, fruitY, score;
enum eDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };
eDirection dir;

void Setup()
{
    gameOver = false;
    dir = STOP;
    x = width / 2;
    y = height / 2;
    fruitX = rand() % width;
    fruitY = rand() % height;
    score = 0;
}

void Draw()
{
    system("clear"); 
    for (int i = 0; i < width + 2; i++) 
        cout << "#";
    cout << endl;

    for (int i = 0; i < height; i++) 
    {
        for (int j = 0; j < width + 2; j++)
        {
            if (j == 0 || j == width + 1)
                cout << "#";
            else   
                cout << " ";
        }
        cout << endl;
    }

    for (int i = 0; i < width + 2; i++) 
        cout << "#";
    cout << endl;
}

void Input()
{
    
}

void Logic()
{

}

int main()
{

    cout << "Starting the game..." << endl;
    Draw();
    
    // Setup();
    // while (!gameOver) 
    // {
    //     Draw();
    //     Input();
    //     Logic();
    //     //sleep(10);sleep(1);
    // }

    return 0;
}