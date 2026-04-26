#include <iostream>
#include <conio.h>
#include <windows.h>
#include <mmsystem.h> 
#pragma comment(lib, "winmm.lib")

using namespace std;


bool gameOver;
const int width = 20, height = 20;
int x, y, fruitX, fruitY, score;
int tailX[100], tailY[100];
int nTail;
int level = 1, speed = 100;

HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);


enum eDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };
eDirection dir;

void setCursorPosition(int x, int y) {
    COORD coord = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(hConsole, coord);
}

void hideCursor() {
    CONSOLE_CURSOR_INFO cursor;
    cursor.dwSize = 1;
    cursor.bVisible = FALSE;
    SetConsoleCursorInfo(hConsole, &cursor);
}

void playBeep() {
    Beep(800, 100); 
}

void Setup() {
    gameOver = false;
    dir = STOP;
    x = width / 2;
    y = height / 2;
    fruitX = rand() % width;
    fruitY = rand() % height;
    score = 0;
    nTail = 0;
}

void Draw() {
    setCursorPosition(0, 0);

    SetConsoleTextAttribute(hConsole, 15);
    for (int i = 0; i < width + 2; i++) cout << "#";
    cout << endl;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {

            if (j == 0) cout << "#";

            if (i == y && j == x) {
                SetConsoleTextAttribute(hConsole, 10);
                cout << "O";
            }
            else if (i == fruitY && j == fruitX) {
                SetConsoleTextAttribute(hConsole, 12); 
                cout << "F";
            }
            else {
                bool print = false;
                for (int k = 0; k < nTail; k++) {
                    if (tailX[k] == j && tailY[k] == i) {
                        SetConsoleTextAttribute(hConsole, 11);
                        cout << "o";
                        print = true;
                    }
                }
                if (!print) {
                    SetConsoleTextAttribute(hConsole, 15);
                    cout << " ";
                }
            }

            if (j == width - 1) cout << "#";
        }
        cout << endl;
    }

    for (int i = 0; i < width + 2; i++) cout << "#";
    cout << endl;

    SetConsoleTextAttribute(hConsole, 14);
    cout << "Score: " << score << "  Level: " << level << endl;
}

void Input() {
    if (_kbhit()) {
        switch (_getch()) {
        case 72: dir = UP; break;    
        case 80: dir = DOWN; break;  
        case 75: dir = LEFT; break;  
        case 77: dir = RIGHT; break; 
        case 'x': gameOver = true; break;
        }
    }
}

void Logic() {
    int prevX = tailX[0], prevY = tailY[0];
    int prev2X, prev2Y;

    tailX[0] = x;
    tailY[0] = y;

    for (int i = 1; i < nTail; i++) {
        prev2X = tailX[i];
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }

    switch (dir) {
    case LEFT: x--; break;
    case RIGHT: x++; break;
    case UP: y--; break;
    case DOWN: y++; break;
    default: break;
    }

    // Wrap
    if (x >= width) x = 0; else if (x < 0) x = width - 1;
    if (y >= height) y = 0; else if (y < 0) y = height - 1;

    // Self collision
    for (int i = 0; i < nTail; i++)
        if (tailX[i] == x && tailY[i] == y)
            gameOver = true;

    // Fruit
    if (x == fruitX && y == fruitY) {
        score += 10;
        playBeep(); // ?? sound
        fruitX = rand() % width;
        fruitY = rand() % height;
        nTail++;
    }

    // Level system
    level = score / 50 + 1;
    speed = 100 - (level * 10);
    if (speed < 30) speed = 30;
}

// Start Menu
void StartMenu() {
    system("cls");
    cout << "=========================\n";
    cout << "   Soulut SNAKE GAME ??  \n";
    cout << "=========================\n";
    cout << "1. Start Game\n";
    cout << "2. Exit\n";
    cout << "Choose option: ";

    int choice;
    cin >> choice;

    if (choice != 1) exit(0);
}

int main() {
    hideCursor();
    StartMenu();
    Setup();

    while (!gameOver) {
        Draw();
        Input();
        Logic();
        Sleep(speed);
    }

    setCursorPosition(0, height + 5);
    SetConsoleTextAttribute(hConsole, 12);
    cout << "GAME OVER!" << endl;
    cout << "Want to Play Again" << endl;
    SetConsoleTextAttribute(hConsole, 15);
    return 0;
}