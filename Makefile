CC=gcc
CFLAGS=-std=c11 -Wall -Werror
LDLIBS=#-lm
OUTPUT=hangman

# targets
all: $(OUTPUT)

$(OUTPUT): hangman.o
	cppcheck --enable=performance,unusedFunction --error-exitcode=1 *.c
	$(CC) $(CFLAGS) hangman.o $(LDLIBS) -o $(OUTPUT)

hangman.o: hangman.c hangman.h
	$(CC) $(CFLAGS) -c hangman.c $(LDLIBS) -o hangman.o

# remove compiled files
clean: 
	rm -rf $(OUTPUT) *.o


