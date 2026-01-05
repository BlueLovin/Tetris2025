#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <time.h>

#include "game.h"

// ai generated, i want to focus on game logic not boring terminal crap
int tty_raw_mode(void)
{
    struct termios t;
    if (tcgetattr(STDIN_FILENO, &t) == -1)
        return -1;
    t.c_lflag &= ~(ICANON | ECHO); /* raw, no echo */
    t.c_cc[VMIN] = 0;              /* return immediately */
    t.c_cc[VTIME] = 0;
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &t) == -1)
        return -1;

    int fl = fcntl(STDIN_FILENO, F_GETFL, 0);
    if (fl == -1)
        return -1;
    if (fcntl(STDIN_FILENO, F_SETFL, fl | O_NONBLOCK) == -1)
        return -1;

    return 0;
}

// also ai gen
/* Returns one of: 0 = none, 'a' = left, 'd' = right, 's' = down, 'w' = rotate, 'q' = quit */
int get_key(void)
{
    static unsigned char buf[4];
    static int n = 0;

    unsigned char c;
    while (read(STDIN_FILENO, &c, 1) == 1)
    {
        if (n == 0 && c == 0x1B)
        { /* possible arrow start */
            buf[n++] = c;
            continue;
        }
        if (n == 1 && c == 0x5B)
        { /* second byte of arrow */
            buf[n++] = c;
            continue;
        }
        if (n == 2)
        { /* third byte: A B C D */
            n = 0;
            switch (c)
            {
            case 0x41:
                return 'w'; /* up    -> rotate */
            case 0x42:
                return 's'; /* down  -> soft drop */
            case 0x43:
                return 'd'; /* right */
            case 0x44:
                return 'a'; /* left  */
            }
        }
        n = 0; /* fall-through: single byte */
        switch (c)
        {
        case 'a':
        case 'A':
            return 'a';
        case 'd':
        case 'D':
            return 'd';
        case 's':
        case 'S':
            return 's';
        case 'w':
        case 'W':
            return 'w';
        case 'q':
        case 'Q':
        case 0x03:
            return 'q'; /* ctrl-c */
        }
    }
    return 0;
}

static int now_ms(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

void game_loop(struct Game *game)
{
    int last_gravity = now_ms();
    const int gravity_delay_ms = 500;

    while (!game->game_over)
    {
        int key = get_key();
        if (key)
        {
            apply_key(game, key); /* move/rotate */
            update_board(game);
            draw_game(game);
        }

        /* gravity tick */
        if (now_ms() - last_gravity >= gravity_delay_ms)
        {
            erase_current_piece(game);

            game->currentPiece->y++;
            if (collision_detected(game))
            {
                game->currentPiece->y--;
                lock_current_piece(game);
                spawn_new_tetromino(game);
            }
            update_board(game);
            draw_game(game);
            last_gravity = now_ms();
        }

        usleep(10 * 1000); /* 10 ms, keeps CPU usage low */
    }

    printf("GAME OVER!");
}

void draw_game(struct Game *game)
{
    printf("\033[H"); // move cursor to top left of terminal
    for (int rowIdx = 0; rowIdx < NUM_ROWS; rowIdx++)
    {
        for (int colIdx = 0; colIdx < NUM_COLS; colIdx++)
        {
            int boardPieceToRender = game->board[rowIdx][colIdx];
            putchar("-##"[boardPieceToRender]);
        }
        putchar('\n');
    }
}

int get_tetromino_width(struct Tetromino *tetromino)
{
    int largestXVal = 0;
    for (int i = 0; i < 4; i++)
    {
        int xOffset = TetrominoShapes[tetromino->shape][tetromino->rotation][i][0];
        if (largestXVal < xOffset)
            largestXVal = xOffset;
    }

    return largestXVal;
}

int can_current_piece_move_there(struct Game *game, int x_offset, int y_offset, int new_rotation)
{
    struct Tetromino *currentPiece = game->currentPiece;
    for (int i = 0; i < 4; i++)
    {
        int pixelXOffset = TetrominoShapes[currentPiece->shape][new_rotation][i][0];
        int pixelYOffset = TetrominoShapes[currentPiece->shape][new_rotation][i][1];
        if (game->board[currentPiece->y + pixelYOffset + y_offset][currentPiece->x + pixelXOffset + x_offset] == 2)
        {
            return 0;
        }
    }

    return 1;
}

void apply_key(struct Game *game, int pressed_key)
{
    if (!pressed_key)
        return;

    struct Tetromino *currentPiece = game->currentPiece;
    int currentPieceWidth = get_tetromino_width(currentPiece);

    if (pressed_key == 'd' && currentPiece->x < NUM_COLS - 1 - currentPieceWidth)
    {
        if (can_current_piece_move_there(game, 1, 0, currentPiece->rotation))
        {
            erase_current_piece(game);
            currentPiece->x++;
        }
    }

    if (pressed_key == 'a' && currentPiece->x > 0)
    {
        if (can_current_piece_move_there(game, -1, 0, currentPiece->rotation))
        {
            erase_current_piece(game);
            currentPiece->x--;
        }
    }

    if (pressed_key == 's')
    {
        if (can_current_piece_move_there(game, 0, 0, currentPiece->rotation + 1))
        {
            erase_current_piece(game);
            currentPiece->rotation++;
        }
    }
}

int collision_detected(struct Game *game)
{
    struct Tetromino *currentPiece = game->currentPiece;

    int minYOffset = 0;
    for (int i = 0; i < 4; i++)
    {
        int yOffset = TetrominoShapes[currentPiece->shape][currentPiece->rotation][i][1];
        if (yOffset > minYOffset)
            minYOffset = yOffset;
    }

    if (currentPiece->y + minYOffset >= NUM_ROWS) // bottom edge reached
        return 1;

    for (int i = 0; i < 4; ++i)
    {
        int x = TetrominoShapes[currentPiece->shape][currentPiece->rotation][i][0];
        int y = TetrominoShapes[currentPiece->shape][currentPiece->rotation][i][1];
        if (game->board[currentPiece->y + y][currentPiece->x + x])
            return 1;
    }

    return 0;
}

void erase_current_piece(struct Game *game)
{
    struct Tetromino *currentPiece = game->currentPiece;
    for (int i = 0; i < 4; i++)
    {
        int x = TetrominoShapes[currentPiece->shape][currentPiece->rotation][i][0];
        int y = TetrominoShapes[currentPiece->shape][currentPiece->rotation][i][1];

        // erase old piece position
        game->board[game->currentPiece->y + y][game->currentPiece->x + x] = 0;
    }
}

void update_board(struct Game *game)
{
    struct Tetromino *currentPiece = game->currentPiece;

    for (int i = 0; i < 4; i++)
    {
        int x = TetrominoShapes[currentPiece->shape][currentPiece->rotation][i][0];
        int y = TetrominoShapes[currentPiece->shape][currentPiece->rotation][i][1];

        // draw new piece
        game->board[currentPiece->y + y][currentPiece->x + x] = 1;
    }
}

void lock_current_piece(struct Game *game)
{
    struct Tetromino *currentPiece = game->currentPiece;
    for (int i = 0; i < 4; ++i)
    {
        int x = TetrominoShapes[currentPiece->shape][currentPiece->rotation][i][0];
        int y = TetrominoShapes[currentPiece->shape][currentPiece->rotation][i][1];
        game->board[currentPiece->y + y][currentPiece->x + x] = 2; // 2 represents a locked piece
    }
}

void spawn_new_tetromino(struct Game *game)
{
    static struct Tetromino storage; /* survives between calls */

    enum Shape randomShape = (rand() % 6);

    storage = (struct Tetromino){.x = 2, .y = 0, .rotation = 0, .shape = randomShape};

    // check for game over
    for (int i = 0; i < 4; ++i)
    {
        int x = TetrominoShapes[storage.shape][storage.rotation][i][0];
        int y = TetrominoShapes[storage.shape][storage.rotation][i][1];

        // space already occupied
        if (game->board[y][x])
        {
            game->game_over = 1;
            return;
        }
    }

    game->currentPiece = &storage;
}

void quit(int signum)
{
    printf("\e[?25h"); // Show term cursor
    printf("Thanks for playing.");
    signal(SIGINT, SIG_DFL);
    raise(SIGINT);
}

int main()
{
    signal(SIGINT, quit);
    srand(time(NULL));
    struct Game g = {.board = {{0, 0, 0, 0, 0, 0, 0},
                               {0, 0, 0, 0, 0, 0, 0},
                               {0, 0, 0, 0, 0, 0, 0},
                               {0, 0, 0, 0, 0, 0, 0},
                               {0, 0, 0, 0, 0, 0, 0},
                               {0, 0, 0, 0, 0, 0, 0},
                               {0, 0, 0, 0, 0, 0, 0},
                               {0, 0, 0, 0, 0, 0, 0},
                               {0, 0, 0, 0, 0, 0, 0},
                               {0, 0, 0, 0, 0, 0, 0}},
                     .GRAVITY_TICK_RATE_MS = 500,
                     .INPUT_TICK_RATE_MS = 50};

    setbuf(stdout, NULL);
    tty_raw_mode();
    printf("\033[H");         // move cursor to top left of terminal
    printf("\033[J");         // Clear term from cursor down
    fputs("\e[?25l", stdout); /* hide the cursor */

    spawn_new_tetromino(&g);

    game_loop(&g);

    return 0;
}