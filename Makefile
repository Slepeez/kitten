CC = gcc
CFLAGS = -Wall -O2
TARGET = kitten
SRC = kitten.c 

all: $(TARGET)

$(TARGET) : $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

.PHONY: clean

clean:
	rm -rf $(TARGET)




