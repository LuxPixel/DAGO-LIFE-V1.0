TARGET = ./build/dago_life

SRC = scripts/*.c

CC = gcc

CFLAGS = -Wall -std=c99 -O2

LIBS = -lraylib -lm -ldl -lpthread -lGL -lX11

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LIBS)

clean:
	rm -f $(TARGET)

rebuild: clean all