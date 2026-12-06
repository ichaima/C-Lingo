CC      = gcc
CFLAGS  = -Wall -std=c11 -g
TARGET  = c-lingo
SRC     = main.c exercices.c correcteur.c

all: $(TARGET)

$(TARGET): $(SRC) structures.h exercices.h correcteur.h
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe *.o test_code.c test_program erreurs.txt

.PHONY: all run clean
