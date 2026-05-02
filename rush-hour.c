#include "rush-hour.h"

#include <string.h>

#include "gba/types.h"


static u16 RushHour_Position(const struct RushHourBoard* board, u16 x, u16 y) {
    return x + board->width * y;
}

#define IS_IN_BOUNDS(board, x, y) \
    ((x) >= 0 && (x) < (board)->width && (y) >= 0 && (y) < (board)->height)

#define RH_BOARD_VALUE_AT(game_board, x, y) \
    (game_board->board)[(RushHour_Position((game_board), (x), (y)))]


enum CreateResult RushHour_MakeDefaultBoard(u16 width, u16 height, u16 startX, u16 startY, u8* board, struct RushHourBoard* game_board) { 
    if (board[startX + width * startY] != 1)
        return CREATE_ERROR;

    game_board->width = width;
    game_board->height = height;
    game_board->startX = startX;
    game_board->startY = startY;
    game_board->board = board;
    
    return CREATE_SUCCESS;
}

enum MoveResult RushHour_MakeMove(u16 x, u16 y, const struct RushHourBoard* game_board, u8* new_board) {
    if (game_board->board[RushHour_Position(game_board, x, y)] == 0) {
        return MOVE_ERROR;
    }
    
    // We try to find if board[x][y] is the end of a car.
    u8 dir_count = 0;
    u16 peerX, peerY;
    u16 decidedX, decidedY;
    for (u8 i = 0; i < 4; i++) {
        peerX = x;
        peerY = y;
        
        if (i == 0 && peerX < game_board->width) peerX++;
        else if (i == 1 && peerY < game_board->height) peerY++;
        else if (i == 2 && peerX > 0) peerX--;
        else if (i == 3 && peerY > 0) peerY--;
        else continue;
        
        if (peerX == x && peerY == y) continue;
        if (RH_BOARD_VALUE_AT(game_board, x, y) == RH_BOARD_VALUE_AT(game_board, peerX, peerY)) { 
            decidedX = peerX;
            decidedY = peerY;
            if (++dir_count >= 2) {
                return MOVE_AMBIGUOUS;
            }
        } 
    } 
    // We know that board[peerX][peerY] contains the proper direction to iterate in.
    u16 nextX = x;
    u16 nextY = y;
    while (IS_IN_BOUNDS(game_board, nextX, nextY) &&
            RH_BOARD_VALUE_AT(game_board, x, y) == RH_BOARD_VALUE_AT(game_board, nextX, nextY)) {
        nextX += (decidedX - x);
        nextY += (decidedY - y); 
    }
    
    if (!IS_IN_BOUNDS(game_board, nextX, nextY) || RH_BOARD_VALUE_AT(game_board, nextX, nextY) != 0) {
        return MOVE_INVALID;
    }
    
    memcpy(new_board, game_board->board, game_board->width * game_board->height * sizeof(new_board[0]));
    new_board[RushHour_Position(game_board, nextX, nextY)] = RH_BOARD_VALUE_AT(game_board, x, y);
    new_board[RushHour_Position(game_board, x, y)] = 0;
    return MOVE_SUCCESS;
}


void RushHour_SetBoard(struct RushHourBoard* game_board, u8* board) {
    game_board->board = board;
}

bool8 RushHour_GameSolved(struct RushHourBoard* game_board) {
  return RH_BOARD_VALUE_AT(game_board, game_board->width - 1, game_board->startY) == 1; 
}
