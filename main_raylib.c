#include "raylib.h"
#include "raymath.h"
#include "rush-hour.h"
#include <assert.h>

static u8 GetCar(const struct RushHourBoard *board, int x, int y)
{
    return board->board[x + board->width * y];
}

static bool DoesCarExist(const struct RushHourBoard *board, int x, int y)
{
    bool isValidX = x >= 0 && x < board->width;
    bool isValidY = y >= 0 && y < board->height;
    return isValidX && isValidY && GetCar(board, x, y) != 0;
}

static u8 GetCarSafe(const struct RushHourBoard *board, int x, int y)
{
    if (!DoesCarExist(board, x, y))
        return 0;

    return GetCar(board, x, y);
}

static int GetCarLength(const struct RushHourBoard *board, int x, int y, int dx, int dy)
{
    int startId = GetCarSafe(board, x, y);

    if (startId == 0)
        return 0;

    int length = 0;
    int currentX = x;
    int currentY = y;
    int currentId = startId;

    while (GetCarSafe(board, currentX, currentY) == startId)
    {
        length++;
        currentX += dx;
        currentY += dy;
    }

    return length;
}

typedef enum {
    AXIS_HORIZONTAL,
    AXIS_VERTICAL,
} Axis;

typedef struct {
    Axis axis;
    int length;
    int id;
    int boardX;
    int boardY;
} Car;

static int FindCars(Car *cars, int max, const struct RushHourBoard *board)
{
    int count = 0;

    for (u16 boardX = 0; boardX < board->width; boardX++)
    {
        for (u16 boardY = 0; boardY < board->height; boardY++)
        {
            u8 carId = GetCar(board, boardX, boardY);

            if (carId > 0)
            {
                u8 prevHorzCarId = GetCarSafe(board, boardX - 1, boardY);
                u8 nextHorzCarId = GetCarSafe(board, boardX + 1, boardY);
                u8 prevVertCarId = GetCarSafe(board, boardX, boardY - 1);
                u8 nextVertCarId = GetCarSafe(board, boardX, boardY + 1);

                if (nextHorzCarId == carId && prevHorzCarId != carId)
                {
                    // Found the start of a horizontal car
                    if (count >= max)
                    {
                        goto done;
                    }

                    Car *car = &cars[count++];
                    car->axis = AXIS_HORIZONTAL;
                    car->length = GetCarLength(board, boardX, boardY, 1, 0);
                    car->id = carId;
                    car->boardX = boardX;
                    car->boardY = boardY;
                }
                else if (nextVertCarId == carId && prevVertCarId != carId)
                {
                    // Found the start of a vertical car
                    if (count >= max)
                    {
                        goto done;
                    }

                    Car *car = &cars[count++];
                    car->axis = AXIS_VERTICAL;
                    car->length = GetCarLength(board, boardX, boardY, 0, 1);
                    car->id = carId;
                    car->boardX = boardX;
                    car->boardY = boardY;
                }
            }
        }
    }

done:
    return count;
}

static void DrawRushHourBoard(const struct RushHourBoard *board, Vector2 origin, float scale)
{
    Vector2 size = (Vector2){scale, scale};

    // Draw the background tiles
    Color evenColor = WHITE;
    Color oddColor = RAYWHITE;

    for (u16 boardX = 0; boardX < board->width; boardX++)
    {
        for (u16 boardY = 0; boardY < board->height; boardY++)
        {
            bool isEven = (boardX + boardY) % 2 == 0;
            Color color = isEven ? evenColor : oddColor;
            Vector2 position = (Vector2){boardX * scale, boardY * scale};
            position = Vector2Add(position, origin);
            DrawRectangleV(position, size, color);
        }
    }

    // Draw the cars
    Color colors[] = {
        [1] = RED,
        [2] = BLUE,
        [3] = GREEN,
        [4] = YELLOW,
    };

    Car cars[32];
    int carCount = FindCars(cars, 32, board);

    for (int carIndex = 0; carIndex < carCount; carIndex++)
    {
        Car *car = &cars[carIndex];
        Color color = colors[car->id];
        Vector2 position = (Vector2){car->boardX * scale, car->boardY * scale};
        position = Vector2Add(position, origin);

        Vector2 size;

        if (car->axis == AXIS_HORIZONTAL)
        {
            size.x = car->length * scale;
            size.y = scale;
        }
        else if (car->axis == AXIS_VERTICAL)
        {
            size.x = scale;
            size.y = car->length * scale;
        }

        DrawRectangleV(position, size, color);
        Vector2 center = Vector2Add(position, Vector2Scale(size, 0.5f));
        DrawText(TextFormat("%i", car->id), center.x, center.y, 32, BLACK);
    }
}

int main(int argc, char **argv)
{
    u8 rushHourData[36] = {
        0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 2,
        1, 1, 1, 0, 0, 2,
        0, 0, 0, 0, 0, 2,
        0, 0, 3, 0, 0, 0,
        0, 0, 3, 0, 0, 0,
    }; 

    struct RushHourBoard rushHourBoard;

    // Initialize the board
    if (RushHour_MakeDefaultBoard(6, 6, 0, 2, rushHourData, &rushHourBoard) == CREATE_ERROR) {
        TraceLog(LOG_ERROR, "Failed to create board.");
        return 1;
    }

    // Run the game
    int width = 800;
    int height = 600;
    float scale = 64;
    InitWindow(width, height, "Rush Hour");
    Vector2 center = (Vector2){width * 0.5f, height * 0.5f};
    Vector2 origin = Vector2Subtract(center, (Vector2){rushHourBoard.width * scale * 0.5f, rushHourBoard.height * scale * 0.5f});

    while (!WindowShouldClose())
    {
        Vector2 mouseRelativePosition = Vector2Subtract(GetMousePosition(), origin);
        int mouseBoardX = Clamp(mouseRelativePosition.x / scale, 0, rushHourBoard.width);
        int mouseBoardY = Clamp(mouseRelativePosition.y / scale, 0, rushHourBoard.height);

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            u8 nextBoard[36];
            enum MoveResult move = RushHour_MakeMove(mouseBoardX, mouseBoardY, &rushHourBoard, nextBoard);

            if (move == MOVE_SUCCESS)
            {
                RushHour_SetBoard(&rushHourBoard, nextBoard);
            }
        }

        BeginDrawing();
        ClearBackground(BLACK);
        DrawRushHourBoard(&rushHourBoard, origin, scale);

        if (RushHour_GameSolved(&rushHourBoard))
            DrawText("Congratulations! You solved the puzzle!", 0, 0, 16, PURPLE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
