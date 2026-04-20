#ifndef RUSH_HOUR_H
#define RUSH_HOUR_H

#include "gba/types.h"


struct RushHourBoard {
    u8* board;
    u16 width;
    u16 height;
    u16 startX;
    u16 startY;
};

enum CreateResult {
  CREATE_ERROR = 0,
  CREATE_SUCCESS = 1,
};

/*
* Rush Hour will use a 2D array with values.
* 0, 0, 0, 0, 0, 0
* 0, 0, 0, 0, 0, 2
* 1, 1, 1, 0, 0, 2
* 0, 0, 0, 0, 0, 2
* 0, 0, 0, 0, 0, 0
* 0, 0, 0, 0, 0, 0
* The goal is to get the "car" (the field of 1's) to the other side (which is blocked by the field of 2's).
* 
* For this representation, we pass 1d arrays because it's easier. 
* For example, (x, y) <----> board[x + width * y]. We can make this easier by using a macro.
*
* By default, we are going to assume that your starter car starts always within a horizontal strip. This makes things easier,
* such as calculating if the game is solved.
*/
enum CreateResult RushHour_MakeDefaultBoard(u16 width, u16 height, u16 startX, u16 startY, u8* game_board, struct RushHourBoard*);

enum MoveResult {
    MOVE_ERROR = 0,
    MOVE_AMBIGUOUS,
    MOVE_INVALID,
    MOVE_SUCCESS,
};

enum MoveResult RushHour_MakeMove(u16 x, u16 y, const struct RushHourBoard* game_board, u8*);

void RushHour_SetBoard(struct RushHourBoard* game_board, u8* board);

bool8 RushHour_GameSolved(struct RushHourBoard* game_board);

#endif // RUSH_HOUR_H 
