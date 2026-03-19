CC = gcc
CFLAGS = -Wall -Wextra -O2
LDLIBS = -lm
TARGET = area
SRC = area.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC) $(LDLIBS)

clean:
	rm -f $(TARGET)

