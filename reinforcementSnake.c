#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TILE_SIZE 50

#define WIDTH_IN_TILES 30
#define HEIGHT_IN_TILES 20

#define WINDOW_WIDTH (WIDTH_IN_TILES * TILE_SIZE)
#define WINDOW_HEIGHT (HEIGHT_IN_TILES * TILE_SIZE)

#define MAX_LENGTH (WIDTH_IN_TILES * HEIGHT_IN_TILES)

#define MOVE_DELAY 150



int player_length = 3;
int fruit_count = 1;

typedef struct {
    int x;
    int y;
} Cell;

enum Direction {
    UP = 0,
    DOWN = 1,
    LEFT = 2,
    RIGHT = 3,
};

const enum Direction Turn_left_perspective[4] = {
    LEFT,
    RIGHT,
    DOWN,
    UP
};

const enum Direction Turn_right_perspective[4] = {
    RIGHT,
    LEFT,
    UP,
    DOWN
};

/** Counts the open area reachable from a starting cell. */
int Count_area(Cell starting_point, Cell player[]);

/** Moves the snake head in the selected direction. */
void Move_player_head(Cell player[], enum Direction d);

/** Moves each body segment forward by one position. */
void Move_player_body(Cell player[]);

/** Moves one body segment into the position of the segment ahead. */
void Move_player_body_part(Cell player[], int place);

/** Returns whether the head touches a fruit. */
bool Check_fruit_collision(Cell player, Cell fruits[]);

/** Returns the Manhattan distance between two cells. */
int Get_manhattan_distance(Cell first, Cell second);

/** Returns the nearest fruit to the snake head. */
Cell Get_closest_fruit(Cell player[], Cell fruits[]);

/** Resets the snake and fruit positions for a game. */
void Reset_game(Cell player[], Cell fruits[], enum Direction *dir);

/** Returns whether the head touches a wall. */
bool Check_wall_collision(Cell player[]);

/** Returns whether the head touches the snake body. */
bool Check_self_collision(Cell player[]);

/** Returns whether a cell touches a wall or snake body. */
bool Check_all_collisions(Cell player[], int x, int y);

/** Returns whether a cell is occupied by the snake body. */
bool Check_if_is_body(Cell player[], int x, int y);

/** Places each fruit on an empty board cell. */
void Respawn_fruit(Cell player[], Cell fruits[]);

/** Converts a relative value into a base-three state value. */
int Turn_into_b3(int num);

/** Returns the state index for the current snake and fruit positions. */
int Get_state(Cell player[], Cell fruit[], enum Direction d);

/** Returns the action with the highest Q-value. */
int Get_best_action(int state);

/** Returns the maximum Q-value for a state. */
float Get_max_q(int state);


// GET STATE
#define WINDOW_CELLS 12
#define FRUIT_DIRECTIONS 9
#define NUMBER_OF_ACTIONS 3

#define GOOD_REWARD 10
#define BAD_REWARD -10

#define GOOD_MINI_REWARD 0.1
#define BAD_MINI_REWARD -0.15

typedef struct {
    float reward;
    bool isDead;
} Result;

#define NUM_STATES ((1 << WINDOW_CELLS) * FRUIT_DIRECTIONS)

float q[NUM_STATES][NUMBER_OF_ACTIONS];

/* action is perspective
straight = 0
left = 1
right = 2 */
/** Applies an action and reports reward and collision status. */
Result Get_result(Cell fruits[], Cell player[], enum Direction *d, int action) {
    if (action == 1) {
        *d = Turn_left_perspective[*d];
    } else if (action == 2) {
        *d = Turn_right_perspective[*d];
    }

    int initial_distance = Get_manhattan_distance(player[0], fruits[0]);

    Move_player_body(player);
    Move_player_head(player, *d);

    Result r = {0.0f, false};

    if (Check_wall_collision(player) || Check_self_collision(player)) {
        r.isDead = true;
        r.reward = BAD_REWARD;
        return r;
    }

    if (Check_fruit_collision(player[0], fruits)) {
        if (player_length < MAX_LENGTH) {
            player[player_length] = player[player_length - 1];
            player_length++;
        }
        Respawn_fruit(player, fruits);
        r.reward = GOOD_REWARD;
        return r;
    }

    if (initial_distance > Get_manhattan_distance(player[0], fruits[0])) {
        r.reward = GOOD_MINI_REWARD;
    } else {
        r.reward = BAD_MINI_REWARD;
    }

    return r;
}

/** Trains the Q-table over a set number of episodes. */
void Train(int episodes) {
    Cell sim_player[MAX_LENGTH];
    Cell sim_fruits[1];
    enum Direction sim_dir;

    //based on player length
    int best_score = player_length;

    for (int i = 0; i < episodes; i++) {
        Reset_game(sim_player, sim_fruits, &sim_dir);

        while (true) {
            int curr_state = Get_state(sim_player, sim_fruits, sim_dir);
            int action = Get_best_action(curr_state);
            Result result = Get_result(sim_fruits, sim_player, &sim_dir, action);

            float r = result.reward;

            int new_state = Get_state(sim_player, sim_fruits, sim_dir);

            float learning_rate = 0.1;
            float gamma = 0.8;
            q[curr_state][action] += learning_rate *
                (r + gamma * Get_max_q(new_state) - q[curr_state][action]);

            if (result.isDead) {
                break;
            }
        }

        if (best_score < player_length) {
            best_score = player_length;
            printf("Best score: %d\n", best_score);
        }
    }
}

/** Selects the best action for a state, breaking ties randomly. */
int Get_best_action(int state) {
    int move_count = NUMBER_OF_ACTIONS;
    float max = q[state][0];
    int index_max = 0;
    for (int i = 1; i < move_count; i++) {
        if (q[state][i] > max) {
            max = q[state][i];
            index_max = i;
        } else if (max == q[state][i]) {
            if (rand() % 2 == 1) {
                index_max = i;
            }
        }
    }
    return index_max;
}

/** Finds the highest Q-value available from a state. */
float Get_max_q(int state) {
    float max = q[state][0];
    for (int i = 1; i < NUMBER_OF_ACTIONS; i++) {
        if (q[state][i] > max) {
            max = q[state][i];
        }
    }
    return max;
}


int window[WINDOW_CELLS][2] = {
                  {0, 2},
         {-1, 1}, {0, 1}, {1, 1},
{-2, 0}, {-1, 0},         {1, 0}, {2, 0},
         {-1, -1}, {0, -1}, {1, -1}
};



int vector_forward[4][2] = {
    {0, -1}, {0, 1}, {-1, 0}, {1, 0} 
};

int vector_right[4][2] = {
    {1, 0}, {-1, 0}, {0, -1}, {0, 1}, 
};

/** Builds the collision and fruit-relative state index. */
int Get_state(Cell player[], Cell fruit[], enum Direction d) {
    int bits = 0;

    // Convert visible collision offsets into a binary state.
    for (int i = 0; i < WINDOW_CELLS; i++) {
        int wx = player[0].x
            + (window[i][1] * vector_forward[d][0])
            + (window[i][0] * vector_right[d][0]);
        int wy = player[0].y
            + (window[i][1] * vector_forward[d][1])
            + (window[i][0] * vector_right[d][1]);
        if (Check_all_collisions(player, wx, wy)) {
            bits += (1 << i);
        }
    }

    Cell goalFruit = fruit[0];
    int dx = goalFruit.x - player[0].x;
    int dy = goalFruit.y - player[0].y;

    int ahead = (dx * vector_forward[d][0]) + (dy * vector_forward[d][1]);
    int right = (dx * vector_right[d][0]) + (dy * vector_right[d][1]);
    //TURN INTO BASE 3 THEN MULTIPLY BITS BY THAT NUMBER

    int row = Turn_into_b3(ahead);
    int col = Turn_into_b3(right);

    int fruit_index = row * 3 + col;

    return bits * 9 + fruit_index;
}

/** Converts a relative fruit position into a base-three category. */
int Turn_into_b3(int num) {
    if (num > 0) return 0;
    if (num == 0) return 1;
    return 2;
}


/** Moves the snake head one tile in its direction. */
void Move_player_head(Cell player[], enum Direction d) {
    if (d == UP) {
        player[0].y--;
    } else if (d == DOWN) {
        player[0].y++;
    } else if (d == LEFT) {
        player[0].x--;
    } else if (d == RIGHT) {
        player[0].x++;
    }
}

/** Copies a body segment forward into the adjacent segment position. */
void Move_player_body_part(Cell player[], int place) {
    if (place != 0) {
        player[place].x = player[place - 1].x;
        player[place].y = player[place - 1].y;
    }
}

/** Moves all snake body segments one tile toward the head. */
void Move_player_body(Cell player[]) {
    for (int i = 0; i < player_length; i++) {
        Move_player_body_part(player, player_length - i - 1);
    }
}

/** Returns whether the given head cell overlaps any fruit. */
bool Check_fruit_collision(Cell player, Cell fruits[]) {
    for (int i = 0; i < fruit_count; i++) {
        if (fruits[i].x == player.x && fruits[i].y == player.y) {
            return true;
        }
    }
    return false;
}

/** Returns the Manhattan distance between two cells. */
int Get_manhattan_distance(Cell first, Cell second) {
    return abs(first.x - second.x) + abs(first.y - second.y);
}

/** Finds the fruit closest to the snake head. */
Cell Get_closest_fruit(Cell player[], Cell fruits[]) {
    int dist = Get_manhattan_distance(player[0], fruits[0]);
    Cell closest = fruits[0];
    for (int i = 1; i < fruit_count; i++) {
        int current_dist = Get_manhattan_distance(player[0], fruits[i]);
        if (current_dist < dist) {
            dist = current_dist;
            closest = fruits[i];
        }
    }
    return closest;
}


/** Returns whether the snake head is outside the board. */
bool Check_wall_collision(Cell player[]) {
    if (player[0].x < 0 || player[0].x >= WIDTH_IN_TILES ||
        player[0].y < 0 || player[0].y >= HEIGHT_IN_TILES) {
        return true;
    }
    return false;
}

/** Returns whether the snake head overlaps its body. */
bool Check_self_collision(Cell player[]) {
    for (int i = 1; i < player_length; i++) {
        if (player[0].x == player[i].x && player[0].y == player[i].y) {
            return true;
        }
    }
    return false;
}

/** Returns whether a cell is blocked by a wall or body segment. */
bool Check_all_collisions(Cell player[], int x, int y) {
    bool output = false;

    for (int i = 1; i < player_length; i++) {
        if (x == player[i].x && y == player[i].y) {
            output = true;
        }
    }

    if (x < 0 || x >= WIDTH_IN_TILES || y < 0 || y >= HEIGHT_IN_TILES) {
        output =  true;
    }
    return output;

}

/** Returns whether a cell is occupied by the snake body. */
bool Check_if_is_body(Cell player[], int x, int y) {
    for (int i = 1; i < player_length; i++) {
        if (x == player[i].x && y == player[i].y) {
            return true;
        }
    }
    return false;
}

/** Respawns fruits in empty board cells. */
void Respawn_fruit(Cell player[], Cell fruits[]) {
    if (player_length >= MAX_LENGTH) return;

    for (int f = 0; f < fruit_count; f++) {
        bool valid = false;
        while (!valid) {
            fruits[f].x = rand() % WIDTH_IN_TILES;
            fruits[f].y = rand() % HEIGHT_IN_TILES;
            valid = true;

            for (int i = 0; i < player_length; i++) {
                if (player[i].x == fruits[f].x && player[i].y == fruits[f].y) {
                    valid = false;
                    break;
                }
            }
        }
    }
}

/** Resets the game state and places a new fruit. */
void Reset_game(Cell player[], Cell fruits[], enum Direction *dir) {
    player_length = 3;
    *dir = RIGHT;
    for (int i = 0; i < player_length; i++) {
        player[i] = (Cell){
            .x = player_length - i,
            .y = HEIGHT_IN_TILES / 2,
        };
    }
    Respawn_fruit(player, fruits);
}

/** Initializes SDL, runs the game loop, and shuts down on exit. */
int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;
    srand((unsigned int)time(NULL));

    Cell player[MAX_LENGTH];
    Cell fruits[MAX_LENGTH];

    enum Direction player_direction = RIGHT;

    Train(10000);

    // Initialize player and fruits
    Reset_game(player, fruits, &player_direction);

    Uint64 timer = SDL_GetTicks();
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Init failed: %s", SDL_GetError());
        return 1;
    }

    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;

    if (!SDL_CreateWindowAndRenderer("Snake", WINDOW_WIDTH, WINDOW_HEIGHT, 0, &window, &renderer)) {
        SDL_Log("Window/Renderer failed to create: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_SetRenderVSync(renderer, 1);

    bool running = true;

    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }

        // Input handling (preventing immediate 180-degree self-collisions on keypress)
        const bool *keys = SDL_GetKeyboardState(NULL);
        if ((keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN]) && player_direction != UP) {
            player_direction = DOWN;
        }
        if ((keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP]) && player_direction != DOWN) {
            player_direction = UP;
        }
        if ((keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT]) && player_direction != RIGHT) {
            player_direction = LEFT;
        }
        if ((keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT]) && player_direction != LEFT) {
            player_direction = RIGHT;
        }

        // Update game
        if (SDL_GetTicks() - timer > MOVE_DELAY) {
            timer = SDL_GetTicks();

            int curr_state = Get_state(player, fruits, player_direction);

            int best_action = Get_best_action(curr_state);

            if (Get_result(fruits, player, &player_direction, best_action).isDead) {
                Reset_game(player, fruits, &player_direction);
            }
        }

        // Drawing
        SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
        SDL_RenderClear(renderer);

        // Draw Player
        for (int i = 0; i < player_length; i++) {
            SDL_FRect player_square_part = {
                (float)(player[i].x * TILE_SIZE),
                (float)(player[i].y * TILE_SIZE),
                (float)TILE_SIZE,
                (float)TILE_SIZE
            };
            if (i != 0) {
                SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); // Body
            } else {
                SDL_SetRenderDrawColor(renderer, 200, 0, 100, 255); // Head
            }
            SDL_RenderFillRect(renderer, &player_square_part);
        }

        // Draw Fruits
        for (int i = 0; i < fruit_count; i++) {
            SDL_FRect fruit_square = {
                (float)(fruits[i].x * TILE_SIZE),
                (float)(fruits[i].y * TILE_SIZE),
                (float)TILE_SIZE,
                (float)TILE_SIZE
            };
            SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
            SDL_RenderFillRect(renderer, &fruit_square);
        }

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}