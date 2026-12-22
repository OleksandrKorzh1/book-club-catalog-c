CC=gcc
CFLAGS=-Wall -Wextra -std=c11 -g
TARGET = katalog
OBJS = main.o ksiazka.o bledy.o

all: $(TARGET)
$(TARGET):$(OBJS)
		$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c bledy.h
ksiazka.o: ksiazka.c ksiazka.h
bledy.o: bledy.c bledy.h ksiazka.h

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)