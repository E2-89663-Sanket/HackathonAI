# Makefile for Library Management System

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -pthread -D_GNU_SOURCE
LDFLAGS = -pthread

# Source files
SERVER_SOURCES = server.c books.c members.c issuerecord.c payment.c reports.c fileutil.c config.c
CLIENT_SOURCES = client.c

# Object files
SERVER_OBJECTS = $(SERVER_SOURCES:.c=.o)
CLIENT_OBJECTS = $(CLIENT_SOURCES:.c=.o)

# Executables
SERVER_TARGET = library_server
CLIENT_TARGET = library_client

# Default target
all: $(SERVER_TARGET) $(CLIENT_TARGET)

# Server target
$(SERVER_TARGET): $(SERVER_OBJECTS)
	$(CC) $(SERVER_OBJECTS) -o $(SERVER_TARGET) $(LDFLAGS)

# Client target
$(CLIENT_TARGET): $(CLIENT_OBJECTS)
	$(CC) $(CLIENT_OBJECTS) -o $(CLIENT_TARGET) $(LDFLAGS)

# Object file compilation
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean target
clean:
	rm -f *.o $(SERVER_TARGET) $(CLIENT_TARGET)
	rm -rf data/

# Install target (creates data directory)
install:
	mkdir -p data

# Run server
run-server: $(SERVER_TARGET) install
	./$(SERVER_TARGET)

# Run client
run-client: $(CLIENT_TARGET)
	./$(CLIENT_TARGET)

.PHONY: all clean install run-server run-client