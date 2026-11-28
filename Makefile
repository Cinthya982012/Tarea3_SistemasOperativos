CC = gcc
CFLAGS = -Wall -Wextra -std=c17
LDFLAGS = -pthread

TARGET = tarea3
SRC = src/main.c src/disk.c
HEADERS = include/disk.h

all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	$(CC) $(CFLAGS) -Iinclude $(SRC) $(LDFLAGS) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean