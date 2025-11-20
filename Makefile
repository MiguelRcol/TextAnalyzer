CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -pedantic -Iinclude
LDFLAGS =
TARGET = bin/text_analyzer
SOURCES = src/main.c src/analyzer.c

$(TARGET): $(SOURCES)
	mkdir -p $(dir $(TARGET))
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET) $(LDFLAGS)

.PHONY: clean
clean:
	rm -f $(TARGET)
