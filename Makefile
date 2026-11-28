CC = gcc
CFLAGS = -Wall -Wextra -std=c17
LDFLAGS = -pthread

TARGET = tarea3

SRC = src/main.c \
      src/disco.c \
      src/archivo.c \
      src/asignacion.c \
      src/simulacion.c

HEADERS = include/disco.h \
          include/archivo.h \
          include/asignacion.h \
          include/simulacion.h

all: $(TARGET)

$(TARGET): $(SRC) $(HEADERS)
	$(CC) $(CFLAGS) -Iinclude $(SRC) $(LDFLAGS) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean