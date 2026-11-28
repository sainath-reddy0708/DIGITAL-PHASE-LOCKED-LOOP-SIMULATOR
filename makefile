CC = gcc

CFLAGS = -Wall -Wextra -std=c11 -Iinclude

LIBS = -lm

SRC = src/main.c src/algorithm.c src/utilities.c

TEST_SRC = tests/test.c src/algorithm.c src/utilities.c

TARGET = pll_simulator

TEST_TARGET = test_pll

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET) $(LIBS)

$(TEST_TARGET): $(TEST_SRC)
	$(CC) $(CFLAGS) $(TEST_SRC) -o $(TEST_TARGET) $(LIBS)

run: $(TARGET)
	./$(TARGET) data/sample_input.txt

test: $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -f $(TARGET) $(TEST_TARGET)

.PHONY: all run test clean
