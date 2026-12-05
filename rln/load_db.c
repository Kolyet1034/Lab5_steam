#include <stdio.h>
#include "function.h"

int load_db(GameList *list, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        // файла еще нет - начинаем с пустой базы, файл появится при первом сохранении
        printf("Файл %s не найден, создана пустая база.\n", filename);
        return 0;
    }

    int id;
    float price, hours;
    char title[MAX_STR];
    char developer[MAX_STR];
    char genre[MAX_STR];

    // читаем 6 полей через '|': %255[^|] читает строку (с пробелами) до '|'
    // == 6 проверяет, что считались все поля, так читается массив неизвестной длины
    while (fscanf(file, "%d|%255[^|]|%255[^|]|%255[^|]|%f|%f\n", &id, title, developer, genre, &price, &hours) == 6) {
        if (is_valid_text(title) && is_valid_text(developer) && is_valid_text(genre)
            && price >= 0 && hours >= 0) { // проверка на ошибки через валидатор
            append_game(list, id, title, developer, genre, price, hours);
        }
    }

    fclose(file);
    printf("Загружено игр: %d\n", list->n);
    return 0;
}
