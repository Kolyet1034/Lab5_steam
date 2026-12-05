#ifndef FUNCTION_H
#define FUNCTION_H

#define MAX_STR 256


typedef struct Game {
    int id;
    char title[MAX_STR];
    char developer[MAX_STR];
    char genre[MAX_STR];
    float price;  
    float hours;  
    struct Game *next;
} Game;


typedef struct GameList {
    Game *first;
    Game *last;
    int n;
} GameList;


int is_valid_text(const char *str);
void append_game(GameList *list, int id, const char *title, const char *developer, const char *genre, float price, float hours);
int load_db(GameList *list, const char *filename);
int save_db(GameList *list, const char *filename);
void clear_buffer(void);
void read_line(char *buf, int size);
Game *get_game_by_id(GameList *list, int id);
int del_game_by_id(GameList *list, int id);
void print_game(const Game *g);
void print_games(GameList *list);
void search_games(GameList *list);
void add_game_ui(GameList *list, const char *filename);
void delete_game_ui(GameList *list, const char *filename);
void edit_game_ui(GameList *list, const char *filename);
void free_list(GameList *list);
void func(GameList *list, const char *filename);

#endif // FUNCTION_H
