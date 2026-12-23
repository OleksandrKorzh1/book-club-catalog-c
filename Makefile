CC=gcc
CFLAGS=-Wall -Wextra -std=c11 -g
TARGET = katalog
OBJS = main.o ksiazka.o bledy.o utils.o

all: $(TARGET)
$(TARGET):$(OBJS)
		$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c ksiazka.h bledy.h utils.h
ksiazka.o: ksiazka.c ksiazka.h utils.h
bledy.o: bledy.c bledy.h ksiazka.h
utils.o: utils.c utils.h

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)