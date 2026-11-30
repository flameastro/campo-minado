CC = gcc
CFLAGS = -Iinclude -c

OBJ = main.o board.o display.o input.o game.o
BIN = jogo

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $^ -o $(BIN)

%.o: src/%.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm *.o $(BIN)

run:
	./${BIN}
