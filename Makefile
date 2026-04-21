CC=gcc
CFLGAS=-Wall -Werror -I$(HOME)/Library/raylib/src
LDFLAGS=-L$(HOME)/Library/raylib/src -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

all: main.x

main.x: main.o
	$(CC) $(CFLGAS) -o $@ $< $(LDFLAGS)

%.o : %.c
	$(CC) $(CFLGAS) -c $<

clean:
	rm -f *~ *.o

realclean: clean
	rm -f *.x