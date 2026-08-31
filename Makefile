CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c99 -Iinclude -O2
SRC = src/max6675.c src/ds18b20.c src/ntc_lut.c tests/test_sensors.c
TARGET = test_sensors

all: $(TARGET)
	./$(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET) *.o *.exe
