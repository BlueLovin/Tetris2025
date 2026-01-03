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

static const int TetrominoShapes[7][4][4][2] = {
    [O] = {
        {{0, 0},
         {0, 1},
         {1, 0},
         {1, 1}},
        {{0, 0},
         {0, 1},
         {1, 0},
         {1, 1}},
        {{0, 0},
         {0, 1},
         {1, 0},
         {1, 1}},
        {{0, 0},
         {0, 1},
         {1, 0},
         {1, 1}}},
    [I] = {{
               {0, 0},
               {0, 1},
               {0, 2},
               {0, 3},
           },
           {
               {1, 0},
               {2, 0},
               {3, 0},
               {4, 0},
           },
           {
               {0, 0},
               {0, 1},
               {0, 2},
               {0, 3},
           },
           {
               {1, 0},
               {2, 0},
               {3, 0},
               {4, 0},
           }},
    [Z] = {{
               {0, 0},
               {1, 0},
               {1, 1},
               {2, 1},
           },
           {
               {1, 0},
               {0, 1},
               {1, 1},
               {0, 2},
           },
           {
               {0, 0},
               {1, 0},
               {1, 1},
               {2, 1},
           },
           {
               {1, 0},
               {0, 1},
               {1, 1},
               {0, 2},
           }},
    [S] = {{
               {0, 1},
               {1, 0},
               {1, 1},
               {2, 0},
           },
           {
               {0, 0},
               {0, 1},
               {1, 1},
               {1, 2},
           },
           {
               {0, 1},
               {1, 0},
               {1, 1},
               {2, 0},
           },
           {
               {0, 0},
               {0, 1},
               {1, 1},
               {1, 2},
           }},
    [L] = {{
               {0, 0},
               {0, 1},
               {0, 2},
               {1, 2},
           },
           {
               {0, 0},
               {0, 1},
               {1, 0},
               {2, 0},
           },
           {
               {0, 0},
               {1, 0},
               {1, 1},
               {1, 2},
           },
           {
               {0, 1},
               {1, 1},
               {2, 1},
               {2, 0},
           }},
    [T] = {{
               {0, 0},
               {1, 0},
               {1, 1},
               {2, 0},
           },
           {
               {1, 0},
               {1, 1},
               {0, 1},
               {1, 2},
           },
           {
               {1, 0},
               {0, 1},
               {1, 1},
               {2, 1},
           },
           {
               {0, 0},
               {0, 1},
               {1, 1},
               {0, 2},
           }},
};

struct Tetromino
{
    int x, y;
    int rotation; // 1,2,3,4
    enum Shape shape;
};

void draw_game(struct Game *game);
void update_board(struct Game *game);
void check_input(struct Game *game);
void spawn_new_tetromino(struct Game *game);
int collision_detected(struct Game *game);