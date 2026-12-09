CC = gcc
CFLAGS = -Wall -pedantic
TARGET = hello_fcs

all: $(TARGET)

$(TARGET): hello_fcs.c
	$(CC) $(CFLAGS) hello_fcs.c -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
