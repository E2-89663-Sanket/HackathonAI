# It seems the Makefile didn't get created properly. Let me recreate it.
makefile_content = '''# Makefile for Library Management System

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

.PHONY: all clean install run-server run-client'''

with open('Makefile', 'w') as f:
    f.write(makefile_content)

print("Created Makefile")

# Now test compilation again
try:
    result = subprocess.run(['make', 'all'], capture_output=True, text=True, cwd='.')
    
    if result.returncode == 0:
        print("✅ Compilation successful!")
        print("Server and client built successfully.")
        
        # List the files created
        files = [f for f in os.listdir('.') if f in ['library_server', 'library_client']]
        if files:
            print(f"Generated executables: {', '.join(files)}")
    else:
        print("❌ Compilation failed:")
        print("STDOUT:", result.stdout)
        print("STDERR:", result.stderr)
        
except Exception as e:
    print(f"Error during compilation: {e}")