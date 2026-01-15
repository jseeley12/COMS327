#include <stdio.h>
/*
*Josh Seeley
*/
#define CHESS_BOARD_SIZE 5
int totalKnightTours = 0;
//checks if move is valid or not
int isMoveValid(int x, int y) {
    return (x >= 0 && y >= 0 && x < CHESS_BOARD_SIZE && y < CHESS_BOARD_SIZE);
}
//prints the tour called to in main function
void displayTour(int knightTour[CHESS_BOARD_SIZE][CHESS_BOARD_SIZE]) {
    int step = 0;

    while (step < CHESS_BOARD_SIZE * CHESS_BOARD_SIZE) {
        for (int i = 0; i < CHESS_BOARD_SIZE; i++) {
            for (int j = 0; j < CHESS_BOARD_SIZE; j++) {
                if (knightTour[i][j] == step) {
                    printf("%d, ", (i * CHESS_BOARD_SIZE) + j + 1);
                }
            }
        }
        step++;
    }

    for (int i = 0; i < CHESS_BOARD_SIZE; i++) {
        for (int j = 0; j < CHESS_BOARD_SIZE; j++) {
            if (knightTour[i][j] == step) {
                printf("%d\n", (i * CHESS_BOARD_SIZE) + j + 1);
            }
        }
    }
}
//finds the knights moves
void findKnightTours(int knightTour[CHESS_BOARD_SIZE][CHESS_BOARD_SIZE], int startX, int startY, int steps) {
    knightTour[startX][startY] = steps;

    if (steps >= CHESS_BOARD_SIZE * CHESS_BOARD_SIZE) {
        displayTour(knightTour);
        knightTour[startX][startY] = 0;
        totalKnightTours++;
        return;
    }
//possible moves
    int rowMoves[] = {2, 1, -1, -2, -2, -1, 1, 2};
    int colMoves[] = {1, 2, 2, 1, -1, -2, -2, -1};

    for (int moveIndex = 0; moveIndex < 8; moveIndex++) {
        int nextX = startX + rowMoves[moveIndex];
        int nextY = startY + colMoves[moveIndex];

        if (isMoveValid(nextX, nextY) && knightTour[nextX][nextY] == 0) {
            findKnightTours(knightTour, nextX, nextY, steps + 1);
        }
    }

    knightTour[startX][startY] = 0;
}

int main(int argc, char *argv[]) {
    int chessKnightTour[CHESS_BOARD_SIZE][CHESS_BOARD_SIZE];

    for (int row = 0; row < CHESS_BOARD_SIZE; row++) {
        for (int col = 0; col < CHESS_BOARD_SIZE; col++) {
            chessKnightTour[row][col] = 0;
        }
    }

    for (int startRow = 0; startRow < CHESS_BOARD_SIZE; startRow++) {
        for (int startCol = 0; startCol < CHESS_BOARD_SIZE; startCol++) {
            findKnightTours(chessKnightTour, startRow, startCol, 1);
        }
    }

    printf("Total number of knight tours: %d\n", totalKnightTours);
    return 0;
}