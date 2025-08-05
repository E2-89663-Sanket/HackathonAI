# It seems like protocol.h wasn't saved properly. Let me check and recreate it
import os
if os.path.exists('protocol.h'):
    with open('protocol.h', 'r') as f:
        content = f.read()
        print("Protocol.h exists and contains:")
        print(content[:200] + "..." if len(content) > 200 else content)
else:
    print("protocol.h does not exist. Creating it now...")
    
    protocol_h_content = '''#ifndef PROTOCOL_H
#define PROTOCOL_H

#define SERVER_PORT 8080
#define MAX_PAYLOAD_SIZE 1024

// Operation codes for different library operations
typedef enum {
    OP_SIGN_IN = 1,
    OP_SIGN_UP = 2,
    OP_EDIT_PROFILE = 3,
    OP_CHANGE_PASSWORD = 4,
    OP_FIND_BOOKS = 5,
    OP_CHECK_AVAILABILITY = 6,
    OP_LIST_ISSUED_BOOKS = 7,
    OP_PAYMENT_HISTORY = 8,
    OP_ADD_BOOK = 9,
    OP_ADD_BOOK_COPY = 10,
    OP_ISSUE_BOOK = 11,
    OP_RETURN_BOOK = 12,
    OP_LIST_ALL_ISSUED = 13,
    OP_TAKE_PAYMENT = 14,
    OP_LIST_USERS = 15,
    OP_SUBJECTWISE_REPORT = 16,
    OP_BOOKWISE_REPORT = 17,
    OP_COLLECTION_REPORT = 18,
    OP_APPOINT_LIBRARIAN = 19
} operation_t;

// Request structure sent from client to server
typedef struct {
    operation_t op;
    char payload[MAX_PAYLOAD_SIZE];
} Request;

// Response structure sent from server to client
typedef struct {
    int status;  // 0 = success, negative = error
    char payload[MAX_PAYLOAD_SIZE];
} Response;

#endif // PROTOCOL_H'''

    with open('protocol.h', 'w') as f:
        f.write(protocol_h_content)
    print("Created protocol.h")

# Now try compilation again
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
        print("❌ Compilation errors:")
        print("STDOUT:", result.stdout)
        print("STDERR:", result.stderr)
        
except Exception as e:
    print(f"Error during compilation: {e}")