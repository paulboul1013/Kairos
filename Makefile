# Makefile for whenwords C implementation
CC = gcc
CFLAGS = -Wall -Wextra -O2
LIBS = -lm

# Source files
SOURCES = whenwords.c
HEADERS = whenwords.h
TEST_SOURCES = test_whenwords.c
EXAMPLE_SOURCES = example.c

# Binary targets
TEST_BIN = test_whenwords
EXAMPLE_BIN = example

all: $(TEST_BIN) $(EXAMPLE_BIN)

$(TEST_BIN): $(TEST_SOURCES) $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) -o $(TEST_BIN) $(TEST_SOURCES) $(SOURCES) $(LIBS)

$(EXAMPLE_BIN): $(EXAMPLE_SOURCES) $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) -o $(EXAMPLE_BIN) $(EXAMPLE_SOURCES) $(SOURCES) $(LIBS)

test: $(TEST_BIN)
	@echo "Running test suite..."
	@./$(TEST_BIN)


run-example: $(EXAMPLE_BIN)
	@echo "Running example..."
	@./$(EXAMPLE_BIN)

clean:
	rm -f $(TEST_BIN) $(EXAMPLE_BIN) *.o

help:
	@echo "whenwords Makefile"
	@echo ""
	@echo "Available targets:"
	@echo "  make             - Compile all binaries (default)"
	@echo "  make test        - Run test suite (compiles if needed)"
	@echo "  make run-example - Run example program (compiles if needed)"
	@echo "  make clean       - Remove build artifacts"
	@echo "  make help        - Show this help message"

.PHONY: all test run-example clean help