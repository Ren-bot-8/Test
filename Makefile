CC      = gcc
CFLAGS  = -Wall -Wextra -O2 -std=c11 -D_POSIX_C_SOURCE=200809L
LDFLAGS = -lm

all: ../test_work/merger test_runner

merger: ../test_work/statdata.o main.o
	$(CC) $(CFLAGS) -o merger statdata.o main.o $(LDFLAGS)

test_runner: ../test_work/statdata.o test.o
	$(CC) $(CFLAGS) -o test_runner statdata.o test.o $(LDFLAGS)

statdata.o: ../test_work/statdata.c statdata.h
main.o: ../test_work/main.c statdata.h
test.o: ../test_work/test.c statdata.h

clean:
	rm -f *.o merger test_runner
