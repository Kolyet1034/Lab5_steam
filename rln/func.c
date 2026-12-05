#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "function.h"

// защита от зацикливания: чтобы буквы не ломали меню
void clear_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// чтение строки с пробелами (названия игр бывают из нескольких слов)
void read_line(char *buf, int size) {
    if (fgets(buf, size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf, "\n")] = '\0'; // убираем перевод строки
}

// добавление новой игры в конец списка
void append_game(GameList *list, int id, const char *title, const char *developer, const char *genre, float price, float hours) {
    Game *node = (Game *)calloc(1, sizeof(Game)); // создание узла
    if (node == NULL) {
        printf("Ошибка памяти.\n");
        return;
    }

    node->id = id;
    strcpy(node->title, title);
    strcpy(node->developer, developer);
    strcpy(node->genre, genre);
    node->price = price;
    node->hours = hours;
    node->next = NULL;

    if (list->first == NULL) { // список пуст: игра и первая, и последняя
        list->first = node;
        list->last = node;
    } else {
        list->last->next = node; // привязываем за последним и сдвигаем указатель конца
        list->last = node;
    }
    list->n++;
}

// поиск узла по ID
Game *get_game_by_id(GameList *list, int id) {
    Game *current = list->first;
    while (current) {
        if (current->id == id) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

// удаление узла по ID
int del_game_by_id(GameList *list, int id) {
    if (list->first == NULL) {
        return 0;
    }

    if (list->first->id == id) { // удаляется первый элемент: сдвигаем начало
        Game *temp = list->first;
        list->first = temp->next;
        if (list->first == NULL) {
            list->last = NULL; // был единственный
        }
        list->n--;
        free(temp);
        return 1;
    }

    Game *prev = list->first; // ищем элемент перед удаляемым
    while (prev->next && prev->next->id != id) {
        prev = prev->next;
    }

    if (prev->next == NULL) {
        return 0;
    }

    Game *current = prev->next;   // то, что удаляется
    prev->next = current->next;   // обходим удаляемый узел
    if (current == list->last) {  // удалили последний: сдвигаем хвост
        list->last = prev;
    }
    list->n--;
    free(current);
    return 1;
}

// освобождение всего списка
void free_list(GameList *list) {
    Game *current = list->first;
    while (current != NULL) {
        Game *next = current->next; // запоминаем адрес до удаления
        free(current);
        current = next;
    }
    list->first = NULL;
    list->last = NULL;
    list->n = 0;
}

void print_game(const Game *g) {
    printf("ID: %d | Название: %s | Разработчик: %s | Жанр: %s | Цена: %.2f руб. | Наиграно: %.1f ч.\n",
           g->id, g->title, g->developer, g->genre, g->price, g->hours);
}

void print_games(GameList *list) {
    if (!list->first) {
        printf("Библиотека пуста.\n");
        return;
    }
    Game *current = list->first;
    while (current) {
        print_game(current);
        current = current->next;
    }
}

// можно воспользоваться * то есть отключить поиск по названию/жанру
void search_games(GameList *list) {
    char title[MAX_STR], genre[MAX_STR];
    int found = 0; // флаг: 0 - совпадений нет, 1 - найдено хотя бы одно

    printf("Название (или *): ");
    read_line(title, MAX_STR);

    printf("Жанр (или *): ");
    read_line(genre, MAX_STR);

    Game *current = list->first;
    while (current) {
        int ok_t = (strcmp(title, "*") == 0) || (strstr(current->title, title) != NULL);
        int ok_g = (strcmp(genre, "*") == 0) || (strstr(current->genre, genre) != NULL);

        if (ok_t && ok_g) { // совпали оба параметра - выводим
            print_game(current);
            found = 1;
        }
        current = current->next;
    }
    if (found == 0) {
        printf("Ничего не найдено.\n");
    }
}

// добавление новой игры
void add_game_ui(GameList *list, const char *filename) {
    char title[MAX_STR], developer[MAX_STR], genre[MAX_STR];
    float price, hours;

    printf("Название: ");
    read_line(title, MAX_STR);
    printf("Разработчик: ");
    read_line(developer, MAX_STR);
    printf("Жанр: ");
    read_line(genre, MAX_STR);

    if (!is_valid_text(title) || !is_valid_text(developer) || !is_valid_text(genre)) {
        printf("Ошибка: поле пустое или содержит символ '|'.\n");
        return;
    }

    printf("Цена (руб.): ");
    if (scanf("%f", &price) != 1 || price < 0) {
        clear_buffer();
        printf("Ошибка: неверная цена.\n");
        return;
    }
    printf("Наиграно часов: ");
    if (scanf("%f", &hours) != 1 || hours < 0) {
        clear_buffer();
        printf("Ошибка: неверное количество часов.\n");
        return;
    }
    clear_buffer();

    int new_id = 1; // новый ID = максимальный + 1
    for (Game *c = list->first; c; c = c->next) {
        if (c->id >= new_id) {
            new_id = c->id + 1;
        }
    }
    append_game(list, new_id, title, developer, genre, price, hours);
    save_db(list, filename); // сохранение в файл
    printf("Игра добавлена (ID: %d).\n", new_id);
}

// удаление игры, защита от некорректного ввода
void delete_game_ui(GameList *list, const char *filename) {
    int id;
    printf("Введите ID для удаления: ");
    if (scanf("%d", &id) != 1) {
        clear_buffer();
        printf("Неверный ввод.\n");
        return;
    }
    clear_buffer();

    if (del_game_by_id(list, id)) {
        save_db(list, filename);
        printf("Игра удалена.\n");
    } else {
        printf("Игра с ID %d не найдена.\n", id);
    }
}

// редактирование игры
void edit_game_ui(GameList *list, const char *filename) {
    int id;
    printf("Введите ID для редактирования: ");
    if (scanf("%d", &id) != 1) {
        clear_buffer();
        printf("Неверный ввод.\n");
        return;
    }
    clear_buffer();

    Game *item = get_game_by_id(list, id);
    if (item == NULL) {
        printf("Игра с ID %d не найдена.\n", id);
        return;
    }

    int field;
    printf("Поле (1-Название, 2-Разработчик, 3-Жанр, 4-Цена, 5-Часы): ");
    if (scanf("%d", &field) != 1) {
        clear_buffer();
        printf("Неверный выбор.\n");
        return;
    }
    clear_buffer();

    char buf[MAX_STR];
    printf("Новое значение: ");
    read_line(buf, MAX_STR);

    if (field >= 1 && field <= 3) {
        if (!is_valid_text(buf)) {
            printf("Ошибка: поле пустое или содержит символ '|'.\n");
            return;
        }
        if (field == 1) strcpy(item->title, buf);
        else if (field == 2) strcpy(item->developer, buf);
        else strcpy(item->genre, buf);
    } else if (field == 4 || field == 5) {
        char *end;
        float val = strtof(buf, &end);
        if (end == buf || *end != '\0' || val < 0) {
            printf("Ошибка: нужно неотрицательное число.\n");
            return;
        }
        if (field == 4) item->price = val;
        else item->hours = val;
    } else {
        printf("Нет такого поля.\n");
        return;
    }

    save_db(list, filename);
    printf("Обновлено.\n");
}

void func(GameList *list, const char *filename) {
    int choice = -1;

    do {
        // реализация интерфейса
        printf("\n--- БИБЛИОТЕКА STEAM (всего игр: %d) ---\n", list->n);
        printf("1. Показать все игры\n");
        printf("2. Поиск (по названию и жанру)\n");
        printf("3. Добавить игру\n");
        printf("4. Удалить игру\n");
        printf("5. Редактировать игру\n");
        printf("0. Выход\n");
        printf("Выбор: ");

        if (scanf("%d", &choice) != 1) { // чистка буфера при вводе букв
            clear_buffer();
            choice = -1;
        } else {
            clear_buffer();
        }

        switch (choice) {
            case 0:
                save_db(list, filename); // финальное сохранение перед выходом
                printf("Выход...\n");
                break;
            case 1: print_games(list); break;
            case 2: search_games(list); break;
            case 3: add_game_ui(list, filename); break;
            case 4: delete_game_ui(list, filename); break;
            case 5: edit_game_ui(list, filename); break;
            default:
                printf("Неверный пункт меню.\n");
                break;
        }
    } while (choice != 0);
}
