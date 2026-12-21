CC=gcc
CFLAGS=-Wall -Wextra -std=c11 -g
TARGET = katalog
OBJS = main.o ksiazka.o

all: $(TARGET)
$(TARGET):$(OBJS)
		$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c
ksiazka.o: ksiazka.c ksiazka.h

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)