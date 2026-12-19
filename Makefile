CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -I.
TARGET = program
SRC = main.c func/is_valid_text.c func/load_db.c func/save_db.c func/func.c
OBJ = $(SRC:.c=.o)


all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

%.o: %.c function.h
	$(CC) $(CFLAGS) -c $< -o $@


run: $(TARGET)
	./$(TARGET)


clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all run clean
