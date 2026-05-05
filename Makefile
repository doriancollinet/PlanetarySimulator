CC=gcc
CFLGAS=-Wall -Werror -I$(HOME)/Library/raylib/src -I$(HOME)/Library/libin103-1.4.2/include
LDFLAGS=-L$(HOME)/Library/raylib/src -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -L$(HOME)/Library/libin103-1.4.2/source -lin103

all: main.x

main.x: main.o data_structures.o physics.o ui.o rendering.o
	$(CC) $(CFLGAS) -o $@ $^ $(LDFLAGS)

%.o : %.c
	$(CC) $(CFLGAS) -c $<

clean:
	rm -f *~ *.o

realclean: clean
	rm -f *.x