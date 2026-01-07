#define NUM_ROWS 10
#define NUM_COLS 7

struct Game
{
    int board[NUM_ROWS][NUM_COLS];
    const int INPUT_TICK_RATE_MS;
    const int GRAVITY_TICK_RATE_MS;
    struct Tetromino *currentPiece;
    int game_over;
};

enum Shape
{
    O,
    I,
    S,
    Z,
    L,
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
               {0, 0},
               {1, 0},
               {2, 0},
               {3, 0},
           },
           {
               {0, 0},
               {0, 1},
               {0, 2},
               {0, 3},
           },
           {
               {0, 0},
               {1, 0},
               {2, 0},
               {3, 0},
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
               {0, 2},
               {1, 1},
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
void apply_key(struct Game *game, int pressed_key);
void spawn_new_tetromino(struct Game *game);
int collision_detected(struct Game *game);
void lock_current_piece(struct Game *game);
void erase_current_piece(struct Game *game);
void clear_row(struct Game *game, int row_num);
void clear_full_rows(struct Game *game);