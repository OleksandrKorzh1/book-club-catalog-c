CC=gcc
CFLAGS=-Wall -Wextra -std=c11 -g
TARGET = katalog
OBJS = main.o ksiazka.o katalog.o plik.o menu.o

all: $(TARGET)
$(TARGET):$(OBJS)
		$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c katalog.h plik.h menu.h
ksiazka.o: ksiazka.c ksiazka.h

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)