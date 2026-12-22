CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Iinclude
TARGET = devicedb
SRCS = src/drone.c src/storage.c src/analysis.c src/main.c
OBJS = build/drone.o build/storage.o build/analysis.o build/main.o
DEPS = include/config.h include/drone.h include/storage.h include/analysis.h

.PHONY: all debug clean

all: $(TARGET)

debug: CFLAGS += -DDEBUG -g -O0
debug: clean $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@

build/drone.o: src/drone.c $(DEPS) | build
	$(CC) $(CFLAGS) -c $< -o $@

build/storage.o: src/storage.c $(DEPS) | build
	$(CC) $(CFLAGS) -c $< -o $@

build/analysis.o: src/analysis.c $(DEPS) | build
	$(CC) $(CFLAGS) -c $< -o $@

build/main.o: src/main.c $(DEPS) | build
	$(CC) $(CFLAGS) -c $< -o $@

build:
	mkdir -p build

clean:
	rm -rf build $(TARGET) $(TARGET).exe
