#include "rush-hour.h"

#include <stdio.h>

// Helper function to visualize the board in the console
void printBoard(const struct RushHourBoard* rb) {
    for (u16 y = 0; y < rb->height; y++) {
        for (u16 x = 0; x < rb->width; x++) {
            // Using the macro logic: board[x + width * y]
            printf("%d ", rb->board[x + rb->width * y]);
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    u8 gBoard[36] = {
        0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 2,
        1, 1, 1, 0, 0, 2,
        0, 0, 0, 0, 0, 2,
        0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0,
    }; 
    
    struct RushHourBoard gRushHourBoard;
    
    // Initialize the board
    if (RushHour_MakeDefaultBoard(6, 6, 0, 2, gBoard, &gRushHourBoard) == CREATE_ERROR) {
        printf("Failed to create board.\n");
        return 1;
    }

    printf("--- Rush Hour Game Started ---\n");

    // Loop until RushHour_GameSolved returns true (1)
    while (!RushHour_GameSolved(&gRushHourBoard)) {
        printBoard(&gRushHourBoard);

        u16 x, y;
        printf("Enter coordinates of the car to move (x y): ");
        
        // Check for Ctrl+D (EOF)
        if (scanf("%hu %hu", &x, &y) != 2) {
            printf("\nExiting game...\n");
            break;
        }


        u8 nextBoard[36];
        enum MoveResult res = RushHour_MakeMove(x, y, &gRushHourBoard, nextBoard);

        if (res == MOVE_SUCCESS) {
            printf("Move successful!\n");
            RushHour_SetBoard(&gRushHourBoard, nextBoard);
        } else if (res == MOVE_INVALID) {
            printf("Invalid move. Path blocked!\n");
        } else if (res == MOVE_AMBIGUOUS) {
            printf("Ambiguous move. Specify direction?\n");
        } else {
            printf("Error making move.\n");
        }
    }

    if (RushHour_GameSolved(&gRushHourBoard)) {
        printBoard(&gRushHourBoard);
        printf("Congratulations! You solved the puzzle!\n");
    }

    return 0;
}
