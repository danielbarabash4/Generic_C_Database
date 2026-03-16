CC = gcc
CFLAGS = -Wall -g

all: myProgram

myProgram: main.o dataFuncs.o
	$(CC) $(CFLAGS) main.o dataFuncs.o -o myProgram

main.o: main.c data.h
	$(CC) $(CFLAGS) -c main.c

dataFuncs.o: dataFuncs.c data.h
	$(CC) $(CFLAGS) -c dataFuncs.c

clean:
	rm -f *.o myProgram