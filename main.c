#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <windows.h>

#define MAX_QUEUE 50
#define INITIAL_SNAKE_LENGTH 3

typedef struct {
    int x;
    int y;
} Segment;

typedef struct {
    int key;
    int snake_num;
} KeyPress;

char game_field[20][20];
char constructor_field[20][20];
int FIELD_WIDTH = 10;
int FIELD_HEIGHT = 10;

int constructor_cursor_x = 0;
int constructor_cursor_y = 0;
int constructor_redraw_needed = 1;

int snake1_keys[4] = {'w', 'a', 's', 'd'};
int snake2_keys[4] = {'i', 'j', 'k', 'l'};
int snake3_keys[4] = {'t', 'f', 'g', 'h'};
int snake4_keys[4] = {'z', 'x', 'c', 'v'};

int auto_food_enabled = 0;  // 0 - выкл, 1 - вкл

char *direction_names[4] = {"ВВЕРХ", "ВЛЕВО", "ВНИЗ", "ВПРАВО"};

KeyPress key_queue[MAX_QUEUE];
int queue_start = 0;
int queue_end = 0;
int queue_size = 0;

Segment snake1[100];
Segment snake2[100];
Segment snake3[100];
Segment snake4[100];

Segment saved_snake1[100];
Segment saved_snake2[100];
Segment saved_snake3[100];
Segment saved_snake4[100];

int snake1_length = 3;
int snake2_length = 3;
int snake3_length = 3;
int snake4_length = 3;

int saved_snake1_length = 0;
int saved_snake2_length = 0;
int saved_snake3_length = 0;
int saved_snake4_length = 0;

int snake1_alive = 1;
int snake2_alive = 1;
int snake3_alive = 1;
int snake4_alive = 1;

char direction1 = 0;
char direction2 = 0;
char direction3 = 0;
char direction4 = 0;

int snake1_growth_pending = 0;
int snake2_growth_pending = 0;
int snake3_growth_pending = 0;
int snake4_growth_pending = 0;

void init_queue() {
    queue_start = 0;
    queue_end = 0;
    queue_size = 0;
}

void add_to_queue(int key, int snake_num) {
    if (queue_size < MAX_QUEUE) {
        key_queue[queue_end].key = key;
        key_queue[queue_end].snake_num = snake_num;
        queue_end = (queue_end + 1) % MAX_QUEUE;
        queue_size++;
    }
}

int get_from_queue(KeyPress *kp) {
    if (queue_size > 0) {
        *kp = key_queue[queue_start];
        queue_start = (queue_start + 1) % MAX_QUEUE;
        queue_size--;
        return 1;
    }
    return 0;
}

void spawn_random_food() {
    int food_count = 0;

    for (int y = 0; y < FIELD_HEIGHT; y++) {
        for (int x = 0; x < FIELD_WIDTH; x++) {
            if (game_field[y][x] == '+') {
                food_count++;
            }
        }
    }

    while (food_count < 3) {
        int x = rand() % FIELD_WIDTH;
        int y = rand() % FIELD_HEIGHT;

        if (game_field[y][x] == '.' &&
            !(x == constructor_cursor_x && y == constructor_cursor_y)) {
            game_field[y][x] = '+';
            food_count++;
        }
    }
}

void collect_game_key_presses() {
    while (_kbhit()) {
        int key = _getch();

        if (key == 27) {
            add_to_queue(27, 0);
            continue;
        }

        if (key >= 'A' && key <= 'Z') {
            key = key + 32;
        }

        if (key == snake1_keys[0]) add_to_queue(snake1_keys[0], 1);
        else if (key == snake1_keys[1]) add_to_queue(snake1_keys[1], 1);
        else if (key == snake1_keys[2]) add_to_queue(snake1_keys[2], 1);
        else if (key == snake1_keys[3]) add_to_queue(snake1_keys[3], 1);

        else if (key == snake2_keys[0]) add_to_queue(snake2_keys[0], 2);
        else if (key == snake2_keys[1]) add_to_queue(snake2_keys[1], 2);
        else if (key == snake2_keys[2]) add_to_queue(snake2_keys[2], 2);
        else if (key == snake2_keys[3]) add_to_queue(snake2_keys[3], 2);

        else if (key == snake3_keys[0]) add_to_queue(snake3_keys[0], 3);
        else if (key == snake3_keys[1]) add_to_queue(snake3_keys[1], 3);
        else if (key == snake3_keys[2]) add_to_queue(snake3_keys[2], 3);
        else if (key == snake3_keys[3]) add_to_queue(snake3_keys[3], 3);

        else if (key == snake4_keys[0]) add_to_queue(snake4_keys[0], 4);
        else if (key == snake4_keys[1]) add_to_queue(snake4_keys[1], 4);
        else if (key == snake4_keys[2]) add_to_queue(snake4_keys[2], 4);
        else if (key == snake4_keys[3]) add_to_queue(snake4_keys[3], 4);
    }
}

void collect_constructor_key_presses() {
    while (_kbhit()) {
        int key = _getch();

        if (key == 27) {
            add_to_queue(27, 0);
            continue;
        }

        if (key == 32) {
            add_to_queue(32, 0);
            continue;
        }

        if (key >= 'A' && key <= 'Z') {
            key = key + 32;
        }

        if (key == 'w') add_to_queue('w', 0);
        else if (key == 'a') add_to_queue('a', 0);
        else if (key == 's') add_to_queue('s', 0);
        else if (key == 'd') add_to_queue('d', 0);
        else if (key == '5' && !auto_food_enabled) add_to_queue('5', 0);
        else if (key >= '1' && key <= '4') add_to_queue(key, 0);
    }
}

void collect_menu_key_presses() {
    while (_kbhit()) {
        int key = _getch();

        if (key == 0 || key == 224) {
            key = _getch();
            if (key == 72) add_to_queue('U', 0);
            else if (key == 80) add_to_queue('D', 0);
            else if (key == 13) add_to_queue(13, 0);
        }
        else if (key == 27) add_to_queue(27, 0);
        else if (key == 13) add_to_queue(13, 0);
        else if (key >= '1' && key <= '4') add_to_queue(key, 0);
    }
}

void load_field_from_constructor() {
    for (int y = 0; y < FIELD_HEIGHT; y++)
        for (int x = 0; x < FIELD_WIDTH; x++)
            game_field[y][x] = constructor_field[y][x];

    saved_snake1_length = 0;
    saved_snake2_length = 0;
    saved_snake3_length = 0;
    saved_snake4_length = 0;

    for (int y = 0; y < FIELD_HEIGHT; y++) {
        for (int x = 0; x < FIELD_WIDTH; x++) {
            switch (constructor_field[y][x]) {
                case '1': saved_snake1[saved_snake1_length++] = (Segment){x, y}; break;
                case '2': saved_snake2[saved_snake2_length++] = (Segment){x, y}; break;
                case '3': saved_snake3[saved_snake3_length++] = (Segment){x, y}; break;
                case '4': saved_snake4[saved_snake4_length++] = (Segment){x, y}; break;
            }
        }
    }

    if (saved_snake1_length == 0 && saved_snake2_length == 0 &&
        saved_snake3_length == 0 && saved_snake4_length == 0) {
        int center_x = FIELD_WIDTH / 2;
        int center_y = FIELD_HEIGHT / 2;

        if (game_field[center_y][center_x] == '.' || game_field[center_y][center_x] == ' ') {
            game_field[center_y][center_x] = '1';
            saved_snake1[saved_snake1_length++] = (Segment){center_x, center_y};
        } else {
            for (int y = 1; y < FIELD_HEIGHT - 1; y++) {
                for (int x = 1; x < FIELD_WIDTH - 1; x++) {
                    if (game_field[y][x] == '.' || game_field[y][x] == ' ') {
                        game_field[y][x] = '1';
                        saved_snake1[saved_snake1_length++] = (Segment){x, y};
                        return;
                    }
                }
            }
        }
    }
}

void init_constructor_field() {
    for (int y = 0; y < FIELD_HEIGHT; y++) {
        for (int x = 0; x < FIELD_WIDTH; x++) {
            constructor_field[y][x] = game_field[y][x];
            if (constructor_field[y][x] == '\0')
                constructor_field[y][x] = '.';
        }
    }

    for (int y = 0; y < FIELD_HEIGHT; y++) {
        for (int x = 0; x < FIELD_WIDTH; x++) {
            if (constructor_field[y][x] >= '1' && constructor_field[y][x] <= '4') {
                constructor_field[y][x] = '.';
            }
        }
    }

    int has_any_snake = 0;
    if (saved_snake1_length > 0) has_any_snake = 1;
    if (saved_snake2_length > 0) has_any_snake = 1;
    if (saved_snake3_length > 0) has_any_snake = 1;
    if (saved_snake4_length > 0) has_any_snake = 1;

    if (!has_any_snake) {
        int center_x = FIELD_WIDTH / 2;
        int center_y = FIELD_HEIGHT / 2;

        if (constructor_field[center_y][center_x] == '.') {
            constructor_field[center_y][center_x] = '1';
            saved_snake1_length = 1;
            saved_snake1[0].x = center_x;
            saved_snake1[0].y = center_y;
        } else {
            int placed = 0;
            for (int y = 1; y < FIELD_HEIGHT - 1 && !placed; y++) {
                for (int x = 1; x < FIELD_WIDTH - 1 && !placed; x++) {
                    if (constructor_field[y][x] == '.') {
                        constructor_field[y][x] = '1';
                        saved_snake1_length = 1;
                        saved_snake1[0].x = x;
                        saved_snake1[0].y = y;
                        placed = 1;
                    }
                }
            }
        }
    }

    if (saved_snake1_length > 0) {
        for (int i = 0; i < saved_snake1_length; i++) {
            int sx = saved_snake1[i].x;
            int sy = saved_snake1[i].y;
            if (sx >= 0 && sx < FIELD_WIDTH && sy >= 0 && sy < FIELD_HEIGHT)
                constructor_field[sy][sx] = '1';
        }
    }
    if (saved_snake2_length > 0) {
        for (int i = 0; i < saved_snake2_length; i++) {
            int sx = saved_snake2[i].x;
            int sy = saved_snake2[i].y;
            if (sx >= 0 && sx < FIELD_WIDTH && sy >= 0 && sy < FIELD_HEIGHT)
                constructor_field[sy][sx] = '2';
        }
    }
    if (saved_snake3_length > 0) {
        for (int i = 0; i < saved_snake3_length; i++) {
            int sx = saved_snake3[i].x;
            int sy = saved_snake3[i].y;
            if (sx >= 0 && sx < FIELD_WIDTH && sy >= 0 && sy < FIELD_HEIGHT)
                constructor_field[sy][sx] = '3';
        }
    }
    if (saved_snake4_length > 0) {
        for (int i = 0; i < saved_snake4_length; i++) {
            int sx = saved_snake4[i].x;
            int sy = saved_snake4[i].y;
            if (sx >= 0 && sx < FIELD_WIDTH && sy >= 0 && sy < FIELD_HEIGHT)
                constructor_field[sy][sx] = '4';
        }
    }

    constructor_cursor_x = FIELD_WIDTH / 2;
    constructor_cursor_y = FIELD_HEIGHT / 2;
    constructor_redraw_needed = 1;
}

void draw_constructor() {
    system("cls");
    printf("          КОНСТРУКТОР УРОВНЕЙ      \n");
    printf("             Поле: %2d x %-2d           \n", FIELD_WIDTH, FIELD_HEIGHT);
    printf("====================================\n\n");

    printf("+");
    for (int i = 0; i < FIELD_WIDTH * 2; i++) printf("-");
    printf("+\n");

    for (int y = 0; y < FIELD_HEIGHT; y++) {
        printf("|");
        for (int x = 0; x < FIELD_WIDTH; x++) {
            if (x == constructor_cursor_x && y == constructor_cursor_y) {
                printf("X ");
            } else {
                char ch = constructor_field[y][x];
                if (ch == '\0') ch = '.';
                printf("%c ", ch);
            }
        }
        printf("|\n");
    }

    printf("+");
    for (int i = 0; i < FIELD_WIDTH * 2; i++) printf("-");
    printf("+\n\n");

    printf("Управление:\n");
    printf("WASD     - движение курсора\n");
    printf("Пробел   - поставить/убрать стену (#)\n");
    printf("1-4      - поставить/убрать гадюк (1–4)\n");

    if (auto_food_enabled) {
        printf("Автоматическая еда: ВКЛ\n");
        printf("(еда генерируется автоматически в игре)\n");
    } else {
        printf("5        - поставить/убрать еду (+)\n");
        printf("Автоматическая еда: ВЫКЛ\n");
    }

    printf("ESC      - выход в меню и сохранение\n\n");
    printf("Стены: '#' | Пусто: '.' | Еда: '+' | Гадюки: '1'-'4'\n");
}

void constructor() {
    init_constructor_field();
    init_queue();

    while (1) {
        if (constructor_redraw_needed) {
            draw_constructor();
            constructor_redraw_needed = 0;
        }

        if (_kbhit()) {
            collect_constructor_key_presses();

            KeyPress kp;
            while (get_from_queue(&kp)) {
                if (kp.key == 27) {
                    load_field_from_constructor();
                    for (int y = 0; y < FIELD_HEIGHT; y++)
                        for (int x = 0; x < FIELD_WIDTH; x++)
                            game_field[y][x] = constructor_field[y][x];
                    return;
                }

                int new_x = constructor_cursor_x;
                int new_y = constructor_cursor_y;
                int moved = 0;

                if (kp.key == 'w') { new_y--; moved = 1; }
                else if (kp.key == 's') { new_y++; moved = 1; }
                else if (kp.key == 'a') { new_x--; moved = 1; }
                else if (kp.key == 'd') { new_x++; moved = 1; }

                if (kp.key == 32) {
                    char *cell = &constructor_field[constructor_cursor_y][constructor_cursor_x];
                    if (*cell >= '1' && *cell <= '4') {
                    } else if (*cell == '.') {
                        *cell = '#';
                    } else if (*cell == '#') {
                        *cell = '.';
                    }
                    constructor_redraw_needed = 1;
                }

                if (kp.key == '5') {
                    if (auto_food_enabled) {
                        continue;
                    }
                    char *cell = &constructor_field[constructor_cursor_y][constructor_cursor_x];
                    if (*cell >= '1' && *cell <= '4') continue;
                    *cell = (*cell == '+') ? '.' : '+';
                    constructor_redraw_needed = 1;
                }

                if (kp.key >= '1' && kp.key <= '4') {
                    char snake_char = kp.key;
                    int cx = constructor_cursor_x;
                    int cy = constructor_cursor_y;
                    char *cell = &constructor_field[cy][cx];

                    if (*cell == '#' || (*cell >= '1' && *cell <= '4' && *cell != snake_char)) {
                        continue;
                    }

                    if (*cell == snake_char) {
                        *cell = '.';
                    } else {
                        for (int y = 0; y < FIELD_HEIGHT; y++) {
                            for (int x = 0; x < FIELD_WIDTH; x++) {
                                if (constructor_field[y][x] == snake_char) {
                                    constructor_field[y][x] = '.';
                                }
                            }
                        }
                        *cell = snake_char;
                    }
                    constructor_redraw_needed = 1;
                }

                if (moved && new_x >= 0 && new_x < FIELD_WIDTH && new_y >= 0 && new_y < FIELD_HEIGHT) {
                    constructor_cursor_x = new_x;
                    constructor_cursor_y = new_y;
                    constructor_redraw_needed = 1;
                }
            }
        }
    }
}

int move_snake(Segment snake[], int length, char direction, int snake_id) {
    Segment old_tail = snake[length - 1];

    for (int i = length - 1; i > 0; i--) {
        snake[i] = snake[i - 1];
    }

    switch (direction) {
        case 'U': snake[0].y--; break;
        case 'D': snake[0].y++; break;
        case 'L': snake[0].x--; break;
        case 'R': snake[0].x++; break;
    }

    if (snake[0].x < 0) snake[0].x = FIELD_WIDTH - 1;
    if (snake[0].x >= FIELD_WIDTH) snake[0].x = 0;
    if (snake[0].y < 0) snake[0].y = FIELD_HEIGHT - 1;
    if (snake[0].y >= FIELD_HEIGHT) snake[0].y = 0;

    int hx = snake[0].x;
    int hy = snake[0].y;

    if (game_field[hy][hx] == '#') return 0;

    for (int s = 1; s <= 4; s++) {
        if (s == snake_id) continue;
        Segment *other_snake = 0;
        int other_length = 0;
        switch (s) {
            case 1: other_snake = snake1; other_length = snake1_length; break;
            case 2: other_snake = snake2; other_length = snake2_length; break;
            case 3: other_snake = snake3; other_length = snake3_length; break;
            case 4: other_snake = snake4; other_length = snake4_length; break;
        }
        for (int i = 0; i < other_length; i++) {
            if (other_snake[i].x == hx && other_snake[i].y == hy)
                return 0;
        }
    }

    for (int i = 1; i < length; i++) {
        if (snake[i].x == hx && snake[i].y == hy) {
            if (!(snake[i].x == old_tail.x && snake[i].y == old_tail.y))
                return 0;
        }
    }

    if (game_field[hy][hx] == '+') {
        game_field[hy][hx] = '.';
        switch (snake_id) {
            case 1: snake1_growth_pending++; break;
            case 2: snake2_growth_pending++; break;
            case 3: snake3_growth_pending++; break;
            case 4: snake4_growth_pending++; break;
        }
    }

    switch (snake_id) {
        case 1:
            if (snake1_growth_pending > 0) {
                snake[snake1_length] = old_tail;
                snake1_length++;
                snake1_growth_pending--;
            }
            break;
        case 2:
            if (snake2_growth_pending > 0) {
                snake[snake2_length] = old_tail;
                snake2_length++;
                snake2_growth_pending--;
            }
            break;
        case 3:
            if (snake3_growth_pending > 0) {
                snake[snake3_length] = old_tail;
                snake3_length++;
                snake3_growth_pending--;
            }
            break;
        case 4:
            if (snake4_growth_pending > 0) {
                snake[snake4_length] = old_tail;
                snake4_length++;
                snake4_growth_pending--;
            }
            break;
    }

    return 1;
}

void init_default_level() {
    for (int y = 0; y < FIELD_HEIGHT; y++) {
        for (int x = 0; x < FIELD_WIDTH; x++) {
            constructor_field[y][x] = '.';
        }
    }

    int wall_x = FIELD_WIDTH / 3;
    int wall_y = FIELD_HEIGHT / 2;
    constructor_field[wall_y][wall_x] = '#';

    int snake_x = FIELD_WIDTH / 2;
    int snake_y = FIELD_HEIGHT / 2;
    constructor_field[snake_y][snake_x] = '1';

    saved_snake1_length = 1;
    saved_snake1[0].x = snake_x;
    saved_snake1[0].y = snake_y;
}

void draw_game_field() {
    system("cls");
    printf("           гадюка скобочка)     \n");
    printf("             Поле: %2d x %-2d           \n", FIELD_WIDTH, FIELD_HEIGHT);
    printf("====================================\n\n");

    printf("+");
    for (int i = 0; i < FIELD_WIDTH * 2; i++) printf("-");
    printf("+\n");

    for (int y = 0; y < FIELD_HEIGHT; y++) {
        printf("|");
        for (int x = 0; x < FIELD_WIDTH; x++) {
            int is_snake_segment = 0;
            char segment_char = ' ';

            if (game_field[y][x] == '#') {
                printf("# ");
                continue;
            }

            if (game_field[y][x] == '+') {
                printf("+ ");
                continue;
            }

            if (snake1_alive) {
                for (int i = 0; i < snake1_length; i++) {
                    if (snake1[i].x == x && snake1[i].y == y) {
                        is_snake_segment = 1;
                        if (i == 0) segment_char = '@';
                        else segment_char = '1';
                        break;
                    }
                }
            }

            if (!is_snake_segment && snake2_alive) {
                for (int i = 0; i < snake2_length; i++) {
                    if (snake2[i].x == x && snake2[i].y == y) {
                        is_snake_segment = 1;
                        if (i == 0) segment_char = '$';
                        else segment_char = '2';
                        break;
                    }
                }
            }

            if (!is_snake_segment && snake3_alive) {
                for (int i = 0; i < snake3_length; i++) {
                    if (snake3[i].x == x && snake3[i].y == y) {
                        is_snake_segment = 1;
                        if (i == 0) segment_char = '&';
                        else segment_char = '3';
                        break;
                    }
                }
            }

            if (!is_snake_segment && snake4_alive) {
                for (int i = 0; i < snake4_length; i++) {
                    if (snake4[i].x == x && snake4[i].y == y) {
                        is_snake_segment = 1;
                        if (i == 0) segment_char = '*';
                        else segment_char = '4';
                        break;
                    }
                }
            }

            if (is_snake_segment) printf("%c ", segment_char);
            else printf("  ");
        }
        printf("|\n");
    }

    printf("+");
    for (int i = 0; i < FIELD_WIDTH * 2; i++) printf("-");
    printf("+\n");

    printf("Гадюка 1 (%c%c%c%c): %s, длина: %d\n",
           snake1_keys[0], snake1_keys[1], snake1_keys[2], snake1_keys[3],
           snake1_alive ? "жива" : "мертва", snake1_length);
    printf("Гадюка 2 (%c%c%c%c): %s, длина: %d\n",
           snake2_keys[0], snake2_keys[1], snake2_keys[2], snake2_keys[3],
           snake2_alive ? "жива" : "меотва", snake2_length);
    printf("Гадюка 3 (%c%c%c%c): %s, длина: %d\n",
           snake3_keys[0], snake3_keys[1], snake3_keys[2], snake3_keys[3],
           snake3_alive ? "жива" : "мертва", snake3_length);
    printf("Гадюка 4 (%c%c%c%c): %s, длина: %d\n",
           snake4_keys[0], snake4_keys[1], snake4_keys[2], snake4_keys[3],
           snake4_alive ? "жива" : "мервта", snake4_length);
    printf("ESC - выход в главное меню\n\n");
}

void reset_snakes() {
    snake1_length = 1;
    snake2_length = 1;
    snake3_length = 1;
    snake4_length = 1;

    snake1_alive = 0;
    snake2_alive = 0;
    snake3_alive = 0;
    snake4_alive = 0;

    direction1 = 0;
    direction2 = 0;
    direction3 = 0;
    direction4 = 0;

    int found1 = 0, found2 = 0, found3 = 0, found4 = 0;

    for (int y = 0; y < FIELD_HEIGHT; y++) {
        for (int x = 0; x < FIELD_WIDTH; x++) {
            switch (game_field[y][x]) {
                case '1': snake1[0].x = x; snake1[0].y = y; snake1_alive = 1; found1 = 1; break;
                case '2': snake2[0].x = x; snake2[0].y = y; snake2_alive = 1; found2 = 1; break;
                case '3': snake3[0].x = x; snake3[0].y = y; snake3_alive = 1; found3 = 1; break;
                case '4': snake4[0].x = x; snake4[0].y = y; snake4_alive = 1; found4 = 1; break;
            }
        }
    }

    if (!found1 && !found2 && !found3 && !found4) {
        for (int y = 0; y < FIELD_HEIGHT; y++) {
            for (int x = 0; x < FIELD_WIDTH; x++) {
                game_field[y][x] = '.';
            }
        }

        for (int y = 0; y < FIELD_HEIGHT; y++) {
            for (int x = 0; x < FIELD_WIDTH; x++) {
                if (y == 0 || y == FIELD_HEIGHT - 1 || x == 0 || x == FIELD_WIDTH - 1) {
                    game_field[y][x] = '#';
                }
            }
        }

        snake1[0].x = FIELD_WIDTH / 2;
        snake1[0].y = FIELD_HEIGHT / 2;
        game_field[snake1[0].y][snake1[0].x] = '1';
        snake1_alive = 1;
    }
}

void play_game() {
    static int first_game = 1;

    if (first_game) {
        first_game = 0;
        init_default_level();
    }

    for (int y = 0; y < FIELD_HEIGHT; y++) {
        for (int x = 0; x < FIELD_WIDTH; x++) {
            game_field[y][x] = constructor_field[y][x];
        }
    }

    if (auto_food_enabled) {
        spawn_random_food();
    }

    snake1_alive = (saved_snake1_length > 0);
    snake2_alive = (saved_snake2_length > 0);
    snake3_alive = (saved_snake3_length > 0);
    snake4_alive = (saved_snake4_length > 0);

    if (snake1_alive) {
        for (int i = 0; i < saved_snake1_length; i++) snake1[i] = saved_snake1[i];
        snake1_length = saved_snake1_length;
    }
    if (snake2_alive) {
        for (int i = 0; i < saved_snake2_length; i++) snake2[i] = saved_snake2[i];
        snake2_length = saved_snake2_length;
    }
    if (snake3_alive) {
        for (int i = 0; i < saved_snake3_length; i++) snake3[i] = saved_snake3[i];
        snake3_length = saved_snake3_length;
    }
    if (snake4_alive) {
        for (int i = 0; i < saved_snake4_length; i++) snake4[i] = saved_snake4[i];
        snake4_length = saved_snake4_length;
    }

    if (!snake1_alive && !snake2_alive && !snake3_alive && !snake4_alive) {
        for (int y = 0; y < FIELD_HEIGHT; y++) {
            for (int x = 0; x < FIELD_WIDTH; x++) {
                char c = game_field[y][x];
                if (c == '1') { snake1[0].x = x; snake1[0].y = y; snake1_alive = 1; snake1_length = 1; }
                else if (c == '2') { snake2[0].x = x; snake2[0].y = y; snake2_alive = 1; snake2_length = 1; }
                else if (c == '3') { snake3[0].x = x; snake3[0].y = y; snake3_alive = 1; snake3_length = 1; }
                else if (c == '4') { snake4[0].x = x; snake4[0].y = y; snake4_alive = 1; snake4_length = 1; }
            }
        }

        if (!snake1_alive && !snake2_alive && !snake3_alive && !snake4_alive) {
            snake1_alive = 1;
            snake1_length = 1;
            snake1[0].x = FIELD_WIDTH / 2;
            snake1[0].y = FIELD_HEIGHT / 2;
        }
    }

    direction1 = direction2 = direction3 = direction4 = 0;
    draw_game_field();

    int food_exists_ever = 0;
    int game_running = 1;

    for (int y = 0; y < FIELD_HEIGHT; y++) {
        for (int x = 0; x < FIELD_WIDTH; x++) {
            if (game_field[y][x] == '+') {
                food_exists_ever = 1;
                break;
            }
        }
        if (food_exists_ever) break;
    }

    while (game_running) {
        collect_game_key_presses();

        KeyPress kp;
        while (get_from_queue(&kp)) {
            if (kp.key == 27) {
                saved_snake1_length = saved_snake2_length = saved_snake3_length = saved_snake4_length = 0;
                return;
            }

            if (kp.snake_num == 1 && snake1_alive) {
                Segment old1[100];
                for (int i = 0; i < snake1_length; i++) old1[i] = snake1[i];

                if (kp.key == snake1_keys[0] && (direction1 != 'D' || snake1_length == 1)) direction1 = 'U';
                else if (kp.key == snake1_keys[2] && (direction1 != 'U' || snake1_length == 1)) direction1 = 'D';
                else if (kp.key == snake1_keys[1] && (direction1 != 'R' || snake1_length == 1)) direction1 = 'L';
                else if (kp.key == snake1_keys[3] && (direction1 != 'L' || snake1_length == 1)) direction1 = 'R';

                if (!direction1) continue;

                if (!move_snake(snake1, snake1_length, direction1, 1)) {
                    for (int i = 0; i < snake1_length; i++) game_field[old1[i].y][old1[i].x] = '#';
                    snake1_alive = 0; snake1_length = 0;
                } else if (snake1_length < INITIAL_SNAKE_LENGTH) {
                    snake1[snake1_length] = old1[snake1_length - 1];
                    snake1_length++;
                } else {
                    int hx = snake1[0].x;
                    int hy = snake1[0].y;
                    if (game_field[hy][hx] == '+') {
                        game_field[hy][hx] = '.';
                        food_exists_ever = 1;
                    }
                }
            }

            if (kp.snake_num == 2 && snake2_alive) {
                Segment old2[100];
                for (int i = 0; i < snake2_length; i++) old2[i] = snake2[i];

                if (kp.key == snake2_keys[0] && (direction2 != 'D' || snake2_length == 1)) direction2 = 'U';
                else if (kp.key == snake2_keys[2] && (direction2 != 'U' || snake2_length == 1)) direction2 = 'D';
                else if (kp.key == snake2_keys[1] && (direction2 != 'R' || snake2_length == 1)) direction2 = 'L';
                else if (kp.key == snake2_keys[3] && (direction2 != 'L' || snake2_length == 1)) direction2 = 'R';

                if (!direction2) continue;

                if (!move_snake(snake2, snake2_length, direction2, 2)) {
                    for (int i = 0; i < snake2_length; i++) game_field[old2[i].y][old2[i].x] = '#';
                    snake2_alive = 0; snake2_length = 0;
                } else if (snake2_length < INITIAL_SNAKE_LENGTH) {
                    snake2[snake2_length] = old2[snake2_length - 1];
                    snake2_length++;
                }
            }

            if (kp.snake_num == 3 && snake3_alive) {
                Segment old3[100];
                for (int i = 0; i < snake3_length; i++) old3[i] = snake3[i];

                if (kp.key == snake3_keys[0] && (direction3 != 'D' || snake3_length == 1)) direction3 = 'U';
                else if (kp.key == snake3_keys[2] && (direction3 != 'U' || snake3_length == 1)) direction3 = 'D';
                else if (kp.key == snake3_keys[1] && (direction3 != 'R' || snake3_length == 1)) direction3 = 'L';
                else if (kp.key == snake3_keys[3] && (direction3 != 'L' || snake3_length == 1)) direction3 = 'R';

                if (!direction3) continue;

                if (!move_snake(snake3, snake3_length, direction3, 3)) {
                    for (int i = 0; i < snake3_length; i++) game_field[old3[i].y][old3[i].x] = '#';
                    snake3_alive = 0; snake3_length = 0;
                } else if (snake3_length < INITIAL_SNAKE_LENGTH) {
                    snake3[snake3_length] = old3[snake3_length - 1];
                    snake3_length++;
                }
            }

            if (kp.snake_num == 4 && snake4_alive) {
                Segment old4[100];
                for (int i = 0; i < snake4_length; i++) old4[i] = snake4[i];

                if (kp.key == snake4_keys[0] && (direction4 != 'D' || snake4_length == 1)) direction4 = 'U';
                else if (kp.key == snake4_keys[2] && (direction4 != 'U' || snake4_length == 1)) direction4 = 'D';
                else if (kp.key == snake4_keys[1] && (direction4 != 'R' || snake4_length == 1)) direction4 = 'L';
                else if (kp.key == snake4_keys[3] && (direction4 != 'L' || snake4_length == 1)) direction4 = 'R';

                if (!direction4) continue;

                if (!move_snake(snake4, snake4_length, direction4, 4)) {
                    for (int i = 0; i < snake4_length; i++) game_field[old4[i].y][old4[i].x] = '#';
                    snake4_alive = 0; snake4_length = 0;
                } else if (snake4_length < INITIAL_SNAKE_LENGTH) {
                    snake4[snake4_length] = old4[snake4_length - 1];
                    snake4_length++;
                }
            }

            if (auto_food_enabled) {
                spawn_random_food();
            }

            draw_game_field();

            if (!auto_food_enabled) {
                int food_left = 0;
                for (int y = 0; y < FIELD_HEIGHT; y++) {
                    for (int x = 0; x < FIELD_WIDTH; x++) {
                        if (game_field[y][x] == '+') {
                            food_left = 1;
                            food_exists_ever = 1;
                            break;
                        }
                    }
                    if (food_left) break;
                }

                if (food_exists_ever && !food_left) {
                    draw_game_field();
                    printf("\nWinner, winner Chicken dinner. Все еды съедены :3 \nнажмите любую кнопошку, чтобы выйти в меню...");
                    _getch();
                    saved_snake1_length = saved_snake2_length = saved_snake3_length = saved_snake4_length = 0;
                    return;
                }
            }

            int alive = snake1_alive + snake2_alive + snake3_alive + snake4_alive;

            if (alive == 0) {
                draw_game_field();
                printf("\nВсе гадюки померли T^T\nнажмите любую кнопошку чтобы начать сначала, ESC — в меню...");
                int ch = _getch();
                if (ch == 27) {
                    saved_snake1_length = saved_snake2_length = saved_snake3_length = saved_snake4_length = 0;
                    return;
                }
                snake1_alive = 1; snake1_length = 1;
                snake1[0].x = FIELD_WIDTH / 2;
                snake1[0].y = FIELD_HEIGHT / 2;
                direction1 = direction2 = direction3 = direction4 = 0;
                if (auto_food_enabled) {
                    spawn_random_food();
                }
                draw_game_field();
            }
        }

        // Sleep(25);
    }
}

int input_number() {
    int number = 0;
    char ch;

    printf("Введите число от 3 до 20: ");

    while (1) {
        ch = _getch();

        if (ch == 13 && number > 0) {
            if (number >= 3 && number <= 20) {
                printf("\n");
                return number;
            }
            printf("\nВведите число от 3 до 20: ");
            number = 0;
        } else if (ch == 8 && number > 0) {
            number /= 10;
            printf("\b \b");
        } else if (ch >= '0' && ch <= '9') {
            int digit = ch - '0';
            int new_number = number * 10 + digit;

            if (new_number <= 20) {
                number = new_number;
                printf("%c", ch);
            }
        }
    }
}

void print_menu(int selected) {
    system("cls");
    printf("====================================\n");
    printf("          гадюки скобочка)      \n");
    printf("====================================\n\n");

    char *operations[] = {
        "1. Играть",
        "2. Настройки",
        "3. Конструктор",
        "4. Выход",
    };

    for (int i = 0; i < 4; i++) {
        if (i == selected - 1) printf("--> ");
        else printf("    ");
        printf("%s\n", operations[i]);
    }

    printf("\nИспользуйте стрелки ВВЕРХ или ВНИЗ для выбора, ENTER для подтверждения\n");
    printf("ESC - выход из игры :( \n");
}

void set_value_m(int *m) {
    system("cls");
    printf("Установите ширину поля\n\n");
    int new_value = input_number();
    if (new_value >= 3 && new_value <= 20) {
        *m = new_value;
        printf("\nШирина поля установлена: %d\n", *m);
    }
    printf("\nНажмите любую кнопошку для продолжения...");
    _getch();
}

void set_value_n(int *n) {
    system("cls");
    printf("Установите высоту поля\n\n");
    int new_value = input_number();
    if (new_value >= 3 && new_value <= 20) {
        *n = new_value;
        printf("\nВысота поля установлена: %d\n", *n);
    }
    printf("\nНажмите любую кнопошку для продолжения...");
    _getch();
}

void setup_control_keys(int snake_num) {
    system("cls");
    printf("НАСТРОЙКА УПРАВЛЕНИЯ ДЛЯ ГАДЮК %d\n\n", snake_num);
    printf("Нажимайте кнопошки которыми хотите управлять гадюкой (кроме функциональных кнопочек: ENTER, СТРЕЛКИ, ЦИФРЫ, ESC)\n\n");

    int *current_keys;
    char *snake_name;

    switch(snake_num) {
        case 1: current_keys = snake1_keys; snake_name = "Гадюка 1"; break;
        case 2: current_keys = snake2_keys; snake_name = "Гадюка 2"; break;
        case 3: current_keys = snake3_keys; snake_name = "Гадюка 3"; break;
        case 4: current_keys = snake4_keys; snake_name = "Гадюка 4"; break;
    }

    printf("Текущие настройки для %s:\n", snake_name);
    for (int i = 0; i < 4; i++) {
        printf("  %s: %c\n", direction_names[i], current_keys[i]);
    }
    printf("\n");

    int new_keys[4] = {0};
    int keys_set = 0;

    while (keys_set < 4) {
        printf("нажмите кнопочку для %s: ", direction_names[keys_set]);

        int key = _getch();

        if (key == 0 || key == 224 || key == 13 || key == 27 ||
            (key >= 112 && key <= 135) ||
            (key >= 37 && key <= 40) ||
            (key >= 96 && key <= 105) ||
            (key >= '1' && key <= '5')) {
            printf(" [запрещенная кнопочка!]\n");
            continue;
        }

        int duplicate = 0;
        for (int i = 0; i < keys_set; i++) {
            if (new_keys[i] == key) {
                duplicate = 1;
                break;
            }
        }

        if (duplicate) {
            printf(" [кнопочка уже используется!]\n");
            continue;
        }

        if (key >= 'A' && key <= 'Z') {
            key = key + 32;
        }

        new_keys[keys_set] = key;
        printf(" [установлено: %c]\n", key);
        keys_set++;
    }

    for (int i = 0; i < 4; i++) {
        current_keys[i] = new_keys[i];
    }

    printf("\nнастройки сохранены! жмите любую кнопошку для продолжения...");
    _getch();
}

void settings() {
    int settings_choice = 1;

    while (1) {
        system("cls");
        printf("НАСТРОЙКИ\n\n");
        printf("Текущий размер поля: %d x %d\n\n", FIELD_WIDTH, FIELD_HEIGHT);

        char settings[8][50];
        strcpy(settings[0], "1. Ширина поля");
        strcpy(settings[1], "2. Высота поля");
        strcpy(settings[2], "3. Управление гадюкой 1");
        strcpy(settings[3], "4. Управление гадюкой 2");
        strcpy(settings[4], "5. Управление гадюкой 3");
        strcpy(settings[5], "6. Управление гадюкой 4");
        if (auto_food_enabled) {
            strcpy(settings[6], "7. Автоматическая еда: ВКЛ");
        } else {
            strcpy(settings[6], "7. Автоматическая еда: ВЫКЛ");
        }
        strcpy(settings[7], "8. Главное меню");

        for (int i = 0; i < 8; i++) {
            if (i == settings_choice - 1) printf("--> ");
            else printf("    ");
            printf("%s\n", settings[i]);
        }

        printf("\nИспользуйте стрелки ВВЕРХ или ВНИЗ для выбора, ENTER для подтверждения\n");

        int key = _getch();
        if (key == 27) return;
        if (key == 0 || key == 224) {
            key = _getch();
            switch (key) {
                case 72: if (settings_choice > 1) settings_choice--; break;
                case 80: if (settings_choice < 8) settings_choice++; break;
            }
        } else if (key == 13) {
            switch (settings_choice) {
                case 1: set_value_m(&FIELD_WIDTH); break;
                case 2: set_value_n(&FIELD_HEIGHT); break;
                case 3: setup_control_keys(1); break;
                case 4: setup_control_keys(2); break;
                case 5: setup_control_keys(3); break;
                case 6: setup_control_keys(4); break;
                case 7: auto_food_enabled = !auto_food_enabled; break;
                case 8: return;
            }
        } else if (key >= '1' && key <= '8') {
            settings_choice = key - '0';
            switch (settings_choice) {
                case 1: set_value_m(&FIELD_WIDTH); break;
                case 2: set_value_n(&FIELD_HEIGHT); break;
                case 3: setup_control_keys(1); break;
                case 4: setup_control_keys(2); break;
                case 5: setup_control_keys(3); break;
                case 6: setup_control_keys(4); break;
                case 7: auto_food_enabled = !auto_food_enabled; break;
                case 8: return;
            }
        }
    }
}

int main() {
    for (int y = 0; y < 20; y++) {
        for (int x = 0; x < 20; x++) {
            game_field[y][x] = '.';
        }
    }

    int choice = 1;

    while (1) {
        print_menu(choice);

        int key = _getch();

        if (key == 27) {
            system("cls");
            printf("\nВыход из игры ( ...\n");
            return 0;
        } else if (key == 0 || key == 224) {
            key = _getch();
            switch (key) {
                case 72: if (choice > 1) choice--; break;
                case 80: if (choice < 4) choice++; break;
            }
        } else if (key == 13) {
            switch (choice) {
                case 1: play_game(); break;
                case 2: settings(); break;
                case 3: constructor(); break;
                case 4: system("cls"); return 0;
            }
        } else if (key >= '1' && key <= '4') {
            choice = key - '0';
            switch (choice) {
                case 1: play_game(); break;
                case 2: settings(); break;
                case 3: constructor(); break;
                case 4: system("cls"); return 0;
            }
        }
    }
}