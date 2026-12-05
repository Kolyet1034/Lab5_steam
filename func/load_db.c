#include <stdio.h>
#include "function.h"

int load_db(GameList *list, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Файл %s не найден, создана пустая база.\n", filename);
        return 0;
    }

    int id;
    float price, hours;
    char title[MAX_STR];
    char developer[MAX_STR];
    char genre[MAX_STR];


    while (fscanf(file, "%d|%255[^|]|%255[^|]|%255[^|]|%f|%f\n", &id, title, developer, genre, &price, &hours) == 6) {
        if (is_valid_text(title) && is_valid_text(developer) && is_valid_text(genre)
            && price >= 0 && hours >= 0) { 
            append_game(list, id, title, developer, genre, price, hours);
        }
    }

    fclose(file);
    printf("Загружено игр: %d\n", list->n);
    return 0;
}
