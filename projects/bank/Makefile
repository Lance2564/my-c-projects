CC = gcc # The compiler (GCC)
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic -O3 -lm

TARGET = bank # Final name of the executable
OBJS = main.o account.o handlers.o input.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

# Compiles main.c into main.o
main.o: main.c account/account.h handlers/handlers.h input/io_and_validation.h
	$(CC) $(CFLAGS) -c main.c

# Compiles account/account.c into account.o
account.o: account/account.c account/account.h
	$(CC) $(CFLAGS) -c account/account.c -o account.o

# Compiles handlers/handlers.c into handlers.o
handlers.o: handlers/handlers.c handlers/handlers.h
	$(CC) $(CFLAGS) -c handlers/handlers.c -o handlers.o 

# Compiles input/io_and_validation.c into input.o
input.o: input/io_and_validation.c input/io_and_validation.h
	$(CC) $(CFLAGS) -c input/io_and_validation.c -o input.o

# Cleans up build artifacts
clean:
	rm -f $(OBJS) $(TARGET)