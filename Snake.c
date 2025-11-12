#include <conio.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#define HEIGHT 20
#define WIDTH 40

int snakeTailX[100], snakeTailY[100];
int snakeTailLen;
int gameover, key, score;
int x, y, fruitx, fruity;
int delay = 150;  // initial speed
int dir = 0;      // current direction

HANDLE hConsole; // for Windows console control

// Function to hide the blinking cursor
void hideCursor() {
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 100;
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

// Function to move the cursor to (x,y)
void setCursorPosition(int x, int y) {
    COORD coord = {x, y};
    SetConsoleCursorPosition(hConsole, coord);
}

void setup() {
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    hideCursor();

    gameover = 0;
    x = WIDTH / 2;
    y = HEIGHT / 2;

    fruitx = rand() % (WIDTH - 1);
    fruity = rand() % (HEIGHT - 1);
    if (fruitx == 0) fruitx = 1;
    if (fruity == 0) fruity = 1;

    score = 0;
    snakeTailLen = 0;
}

void draw() {
    // Instead of clearing screen, move cursor to top-left
    setCursorPosition(0, 0);

    // Top wall (pass through)
    for (int i = 0; i < WIDTH + 2; i++)
        printf("-");
    printf("\n");

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j <= WIDTH; j++) {
            if (j == 0 || j == WIDTH)
                printf("#");
            else if (i == y && j == x)
                printf("O");
            else if (i == fruity && j == fruitx)
                printf("*");
            else {
                int prTail = 0;
                for (int k = 0; k < snakeTailLen; k++) {
                    if (snakeTailX[k] == j && snakeTailY[k] == i) {
                        printf("o");
                        prTail = 1;
                        break;
                    }
                }
                if (!prTail)
                    printf(" ");
            }
        }
        printf("\n");
    }

    // Bottom wall (pass through)
    for (int i = 0; i < WIDTH + 2; i++)
        printf("-");
    printf("\n");

    printf("Score = %d\n", score);
    printf("Press W, A, S, D to move. X to quit.\n");
}

void input() {
    if (kbhit()) {
        char ch = tolower(getch());
        switch (ch) {
        case 'a':
            if (dir != 2) key = 1; // left
            break;
        case 'd':
            if (dir != 1) key = 2; // right
            break;
        case 'w':
            if (dir != 4) key = 3; // up
            break;
        case 's':
            if (dir != 3) key = 4; // down
            break;
        case 'x':
            gameover = 1;
            break;
        }
    }
}

void logic() {
    int prevX = snakeTailX[0];
    int prevY = snakeTailY[0];
    int prev2X, prev2Y;

    snakeTailX[0] = x;
    snakeTailY[0] = y;

    for (int i = 1; i < snakeTailLen; i++) {
        prev2X = snakeTailX[i];
        prev2Y = snakeTailY[i];
        snakeTailX[i] = prevX;
        snakeTailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }

    dir = key;
    switch (dir) {
    case 1: x--; break;
    case 2: x++; break;
    case 3: y--; break;
    case 4: y++; break;
    }

    // Vertical pass-through (---)
    if (y < 0) y = HEIGHT - 1;
    else if (y >= HEIGHT) y = 0;

    // Horizontal walls (##) cause game over
    if (x <= 0 || x >= WIDTH)
        gameover = 1;

    // Tail collision
    for (int i = 0; i < snakeTailLen; i++)
        if (snakeTailX[i] == x && snakeTailY[i] == y)
            gameover = 1;

    // Eat fruit
    if (x == fruitx && y == fruity) {
        score += 10;
        snakeTailLen++;

        fruitx = rand() % (WIDTH - 1);
        fruity = rand() % (HEIGHT - 1);
        if (fruitx == 0) fruitx = 1;
        if (fruity == 0) fruity = 1;

        if (delay > 50)
            delay -= 3;
    }
}

int main() {
    setup();
    while (!gameover) {
        draw();
        input();
        logic();
        Sleep(delay);
    }

    setCursorPosition(0, HEIGHT + 5);
    printf("\n=== GAME OVER ===\n");
    printf("Final Score: %d\n", score);
    return 0;
}
