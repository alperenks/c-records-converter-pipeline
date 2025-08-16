CC=gcc
CFLAGS=-O2 -std=c11 -Wall

SRC=src/records_pipeline.c
BIN=records_pipeline

all: $(BIN)

$(BIN): $(SRC)
	$(CC) $(CFLAGS) -o $(BIN) $(SRC)

run: $(BIN)
	./$(BIN)

clean:
	rm -f $(BIN) *.o
