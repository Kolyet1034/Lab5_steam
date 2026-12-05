CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -I.
TARGET = program
SRC = main.c rln/is_valid_text.c rln/load_db.c rln/save_db.c rln/func.c
OBJ = $(SRC:.c=.o)

# сборка: make
all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

%.o: %.c function.h
	$(CC) $(CFLAGS) -c $< -o $@

# запуск: make run
run: $(TARGET)
	./$(TARGET)

# очистка: make clean
clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all run clean
