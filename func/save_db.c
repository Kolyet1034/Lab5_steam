#include <stdio.h>
#include "function.h"

int save_db(GameList *list, const char *filename) {
    FILE *file = fopen(filename, "w"); 
    if (file == NULL) {
        printf("Не удалось открыть файл для записи.\n");
        return -1;
    }

    Game *current = list->first;
    while (current != NULL) { 
        fprintf(file, "%d|%s|%s|%s|%.2f|%.1f\n",
                current->id,
                current->title,
                current->developer,
                current->genre,
                current->price,
                current->hours);
        current = current->next;
    }

    fclose(file); 
    return 0;
}
