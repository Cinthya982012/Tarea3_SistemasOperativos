CC = gcc
CFLAGS = -Wall -Wextra -std=c17
LDFLAGS = -pthread

TARGET = tarea3
SRC = src/main.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) $(LDFLAGS) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)