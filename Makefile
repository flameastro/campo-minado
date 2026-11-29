CC = gcc
CFLAGS = -c

OBJ = main.o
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
