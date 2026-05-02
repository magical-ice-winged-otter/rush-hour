#include <gtest/gtest.h>
#include <gmock/gmock.h>

extern "C" {
    #include "gba/types.h"
    #include "rush-hour.h"
}

using ::testing::ElementsAreArray;


constexpr u8 WIDTH = 6;
constexpr u8 HEIGHT = 6;

TEST(RushHourLogic, InitialSuccessState) {
    struct RushHourBoard gRushHourBoard;
    u8 gBoard[WIDTH * HEIGHT] = {
       0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 2,
       1, 1, 1, 0, 0, 2,
       0, 0, 0, 0, 0, 2,
       0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0,
    };
    EXPECT_EQ(
        RushHour_MakeDefaultBoard(WIDTH, HEIGHT, 0, 2, gBoard, &gRushHourBoard), 
        CREATE_SUCCESS);
    EXPECT_EQ(gRushHourBoard.width, 6);
    EXPECT_EQ(gRushHourBoard.height, 6);
    EXPECT_EQ(gRushHourBoard.startX, 0);
    EXPECT_EQ(gRushHourBoard.startY, 2);
}

TEST(RushHourLogic, InitialErrorState) {
    struct RushHourBoard gRushHourBoard;
    u8 gBoard[WIDTH * HEIGHT] = {
       0, 0, 0, 0, 0, 0,
       0, 1, 0, 0, 0, 2,
       0, 1, 0, 0, 0, 2,
       0, 1, 0, 0, 0, 2,
       0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0,
    };
    EXPECT_EQ(
        RushHour_MakeDefaultBoard(WIDTH, HEIGHT, 0, 2, gBoard, &gRushHourBoard), 
        CREATE_ERROR);
    EXPECT_NE(gRushHourBoard.width, 6);
    EXPECT_NE(gRushHourBoard.height, 6);
    EXPECT_NE(gRushHourBoard.startX, 0);
    EXPECT_NE(gRushHourBoard.startY, 2);
}

TEST(RushHourLogic, WinningBoard) {
    struct RushHourBoard gRushHourBoard;
    u8 gBoard[WIDTH * HEIGHT] = {
       0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0,
       1, 1, 1, 0, 0, 0,
       0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0,
    };
    ASSERT_EQ(
        RushHour_MakeDefaultBoard(WIDTH, HEIGHT, 0, 2, gBoard, &gRushHourBoard), 
        CREATE_SUCCESS);

    // A winning board is defined as the car having reached the end.
    u8 gWinningBoard[WIDTH * HEIGHT] = {
       0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0,
       0, 0, 0, 1, 1, 1,
       0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0,
    };
    RushHour_SetBoard(&gRushHourBoard, gWinningBoard);
    EXPECT_EQ(RushHour_GameSolved(&gRushHourBoard), TRUE);
}

TEST(RushHourLogic, MoveSuccess) {
    struct RushHourBoard gRushHourBoard;
    u8 gBoard[WIDTH * HEIGHT] = {
       0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 2,
       1, 1, 1, 0, 0, 2,
       0, 0, 0, 0, 0, 2,
       0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0,
    };
    ASSERT_EQ(
        RushHour_MakeDefaultBoard(WIDTH, HEIGHT, 0, 2, gBoard, &gRushHourBoard), 
        CREATE_SUCCESS);
    u8 nextBoard_1[WIDTH * HEIGHT];
    ASSERT_EQ(RushHour_MakeMove(0, 2, &gRushHourBoard, nextBoard_1), MOVE_SUCCESS);
    EXPECT_THAT(nextBoard_1, ElementsAreArray({
       0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 2,
       0, 1, 1, 1, 0, 2,
       0, 0, 0, 0, 0, 2,
       0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0,
    }));
    RushHour_SetBoard(&gRushHourBoard, nextBoard_1);

    // We can move backwards.
    u8 nextBoard_2[WIDTH * HEIGHT];
    ASSERT_EQ(RushHour_MakeMove(3, 2, &gRushHourBoard, nextBoard_2), MOVE_SUCCESS);
    EXPECT_THAT(nextBoard_2, ElementsAreArray({
       0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 2,
       1, 1, 1, 0, 0, 2,
       0, 0, 0, 0, 0, 2,
       0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0,
    }));
    RushHour_SetBoard(&gRushHourBoard, nextBoard_2);

    // We can move the other car (2's).
    u8 nextBoard_3[WIDTH * HEIGHT];
    ASSERT_EQ(RushHour_MakeMove(5, 1, &gRushHourBoard, nextBoard_3), MOVE_SUCCESS);
    EXPECT_THAT(nextBoard_3, ElementsAreArray({
       0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0,
       1, 1, 1, 0, 0, 2,
       0, 0, 0, 0, 0, 2,
       0, 0, 0, 0, 0, 2,
       0, 0, 0, 0, 0, 0,
    }));
}

TEST(RushHourLogic, MoveAmbiguous) {
    struct RushHourBoard gRushHourBoard;
    u8 gBoard[WIDTH * HEIGHT] = {
       0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 2,
       0, 1, 1, 1, 0, 2,
       0, 0, 0, 0, 0, 2,
       0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0,
    };
    ASSERT_EQ(
        RushHour_MakeDefaultBoard(WIDTH, HEIGHT, 1, 2, gBoard, &gRushHourBoard), 
        CREATE_SUCCESS);
    u8 nextBoard_1[WIDTH * HEIGHT];
    EXPECT_EQ(RushHour_MakeMove(2, 2, &gRushHourBoard, nextBoard_1), MOVE_AMBIGUOUS) << "Move (2, 2) should be ambigious!";
}

TEST(RushHourLogic, MoveInvalid) {
    struct RushHourBoard gRushHourBoard;
    u8 gBoard[WIDTH * HEIGHT] = {
       0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 2,
       0, 0, 1, 1, 1, 2,
       0, 0, 0, 0, 0, 2,
       0, 0, 0, 0, 0, 0,
       0, 0, 0, 0, 0, 0,
    };
    ASSERT_EQ(
        RushHour_MakeDefaultBoard(WIDTH, HEIGHT, 2, 2, gBoard, &gRushHourBoard), 
        CREATE_SUCCESS);
    u8 nextBoard_1[WIDTH * HEIGHT];
    EXPECT_EQ(RushHour_MakeMove(2, 2, &gRushHourBoard, nextBoard_1), MOVE_INVALID) << "Move (2, 2) should be blocked!";
}
