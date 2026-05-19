CC=gcc
CFLAGS=-Wall -Werror -I$(HOME)/Library/raylib/src -I$(HOME)/Library/libin103-1.4.2/include
LDFLAGS=-L$(HOME)/Library/raylib/src -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -L$(HOME)/Library/libin103-1.4.2/source -lin103

all: main.x

main.x: main.o data_structures.o physics.o ui.o rendering.o launcher.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o : %.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *~ *.o

realclean: clean
	rm -f *.x