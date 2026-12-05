#include <stdio.h>
#include <stdlib.h>
#include "function.h"

int main() {
    GameList db = { NULL, NULL, 0 }; 
    char filename[256];              

    printf("Введите имя файла базы (например, base.txt): ");
    if (scanf("%255s", filename) != 1) { 
        return 1;
    }
    clear_buffer();

    if (load_db(&db, filename) != 0) {
        return 1;
    }

    func(&db, filename); 

    free_list(&db); 
    return 0;
}
