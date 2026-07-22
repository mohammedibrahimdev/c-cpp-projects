#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

#define MAX 100
#define N 20

// Snake arrays
int snakex[MAX], snakey[MAX];
int length = 3;
int score = 0;

// Food position
int foodx, foody;

// Direction
char dir = 'D';

// Function to get high score (default 50 if file missing)
int getHighScore() {
    int highscore = 50; // default high score
    FILE *file = fopen("D:\\highscore.txt", "r");
    if (file != NULL) {
        fscanf(file, "%d", &highscore);
        fclose(file);
    }
    return highscore;
}

// Function to update high score if beaten
void updateHighScore(int score) {
    int highscore = getHighScore();
    if (score > highscore) {
        FILE *file = fopen("D:\\highscore.txt", "w");
        if (file != NULL) {
            fprintf(file, "%d", score);
            fclose(file);
        }
    }
}

// Function to spawn food at random location
void spawnFood() {
    foodx = rand() % (N - 2) + 1;
    foody = rand() % (N - 2) + 1;
}

// Function to draw grid, snake, and food
void drawGrid(int highscore) {
    int x, y, printed, i;
    system("cls");
    for (y = 0; y < N; y++) {
        for (x = 0; x < N; x++) {
            printed = 0;
            // WALL
            if (y == 0 || y == N-1 || x == 0 || x == N-1) {
                printf("#");
                continue;
            }
            // HEAD
            if (x == snakex[0] && y == snakey[0]) {
                printf("@");
                printed = 1;
            } else {
                // BODY + TAIL
                for (i = 1; i < length; i++) {
                    if (x == snakex[i] && y == snakey[i]) {
                        printf("O");
                        printed = 1;
                        break;
                    }
                }
                // FOOD
                if (!printed && x == foodx && y == foody) {
                    printf("*");
                    printed = 1;
                }
                // EMPTY SPACE
                if (!printed) printf(" ");
            }
        }
        printf("\n");
    }
    printf("SCORE: %d  LENGTH: %d  HIGH SCORE: %d\n", score, length, highscore);
}

// Function to handle input
void getInput() {
    char key;
    if (_kbhit()) {
        key = _getch();
        if ((key == 'W' || key == 'w') && dir != 'S') dir = 'W';
        if ((key == 'S' || key == 's') && dir != 'W') dir = 'S';
        if ((key == 'A' || key == 'a') && dir != 'D') dir = 'A';
        if ((key == 'D' || key == 'd') && dir != 'A') dir = 'D';
    }
}

// Function to move the snake
void moveSnake() {
    int i;
    // Move body
    for (i = length - 1; i > 0; i--) {
        snakex[i] = snakex[i - 1];
        snakey[i] = snakey[i - 1];
    }
    // Move head
    if (dir == 'W') snakey[0]--;
    if (dir == 'S') snakey[0]++;
    if (dir == 'A') snakex[0]--;
    if (dir == 'D') snakex[0]++;
}

// Function to check collisions
int checkCollision() {
    int i;
    // Wall collision
    if (snakex[0] <= 0 || snakex[0] >= N-1 || snakey[0] <= 0 || snakey[0] >= N-1) {
        printf("\nGAME OVER! YOU HIT THE WALL\n");
        return 1;
    }
    // Self collision
    for (i = 1; i < length; i++) {
        if (snakex[0] == snakex[i] && snakey[0] == snakey[i]) {
            printf("\nGAME OVER! YOU RAN INTO YOURSELF\n");
            return 1;
        }
    }
    return 0;
}

// Function to handle eating food
void eatFood() {
    if (snakex[0] == foodx && snakey[0] == foody) {
        score++;
        length++;
        // Add new tail at previous tail position
        snakex[length - 1] = snakex[length - 2];
        snakey[length - 1] = snakey[length - 2];
        spawnFood();
    }
}

// Main function
int main() {
    srand(time(0));

    // Initial snake position
    snakex[0] = 5; snakey[0] = 5; // Head
    snakex[1] = 5; snakey[1] = 4; // Body
    snakex[2] = 5; snakey[2] = 3; // Tail

    spawnFood();

    while (1) {
        int highscore = getHighScore();
        drawGrid(highscore);
        getInput();
        moveSnake();
        eatFood();
        updateHighScore(score);

        if (checkCollision()) break;

        Sleep(150);
    }

    printf("FINAL SCORE: %d\n", score);
    return 0;
}