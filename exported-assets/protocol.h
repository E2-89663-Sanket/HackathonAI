#ifndef PROTOCOL_H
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

#endif // PROTOCOL_H