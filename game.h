#define NUM_ROWS 10
#define NUM_COLS 7

struct Game
{
    int board[NUM_ROWS][NUM_COLS];
    const int TICK_RATE;
    struct Tetromino *currentPiece;
};

enum Shape
{
    O,
    I,
    S,
    Z,
    L,
    J,
    T
};

static const int TetrominoShapes[7][4][4] = {
    [O] = {
        {0, 0, 0, 0},
        {0, 1, 1, 0},
        {0, 1, 1, 0},
        {0, 0, 0, 0}},
    [I] = {{0, 1, 0, 0}, {0, 1, 0, 0}, {0, 1, 0, 0}, {0, 1, 0, 0}},
    [S] = {
        {0, 0, 1, 1},
        {1, 1, 0, 0},
        {0, 0, 0, 0},
        {0, 0, 0, 0},
    },
    [Z] = {{1, 1, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
    [L] = {{1, 0, 0, 0}, {1, 0, 0, 0}, {1, 0, 0, 0}, {1, 0, 0, 0}},
    [L] = {{0, 1, 0, 0}, {0, 1, 0, 0}, {0, 1, 0, 0}, {1, 1, 0, 0}},
    [T] = {{1, 1, 1, 0}, {0, 1, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}},
};

struct Tetromino
{
    int x, y;
    enum Shape shape;
};

void draw_game(struct Game *game);
void check_input(struct Game *game);