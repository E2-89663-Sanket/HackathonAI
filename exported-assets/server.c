#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <pthread.h>
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>
#include "protocol.h"
#include "books.h"
#include "members.h"
#include "issuerecord.h"
#include "payment.h"
#include "reports.h"
#include "config.h"

#define MAX_CLIENTS 10

// Global mutex for file operations to ensure thread safety
pthread_mutex_t file_mutex = PTHREAD_MUTEX_INITIALIZER;

// Function prototypes
void *client_handler(void *arg);
int handle_sign_in(const char *payload, char *response);
int handle_sign_up(const char *payload, char *response);
int handle_edit_profile(const char *payload, char *response);
int handle_change_password(const char *payload, char *response);
int handle_find_books(const char *payload, char *response);
int handle_check_availability(const char *payload, char *response);
int handle_list_issued_books(const char *payload, char *response);
int handle_payment_history(const char *payload, char *response);
int handle_add_book(const char *payload, char *response);
int handle_add_book_copy(const char *payload, char *response);
int handle_issue_book(const char *payload, char *response);
int handle_return_book(const char *payload, char *response);
int handle_list_all_issued(const char *payload, char *response);
int handle_take_payment(const char *payload, char *response);
int handle_list_users(const char *payload, char *response);
int handle_subjectwise_report(const char *payload, char *response);
int handle_bookwise_report(const char *payload, char *response);
int handle_collection_report(const char *payload, char *response);
int handle_appoint_librarian(const char *payload, char *response);

int main() {
    int server_fd, client_fd;
    struct sockaddr_in addr;
    socklen_t addrlen = sizeof(addr);

    // Initialize configuration
    config_init();

    // Create data directory and files if they don't exist
    system("mkdir -p data");
    create_file_if_not_exists(MEMBERS_FILE);
    create_file_if_not_exists(BOOKS_FILE);
    create_file_if_not_exists(COPIES_FILE);
    create_file_if_not_exists(ISSUES_FILE);
    create_file_if_not_exists(PAYMENTS_FILE);

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("Socket creation failed");
        return 1;
    }

    // Set socket options
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt failed");
        close(server_fd);
        return 1;
    }

    // Bind socket
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(SERVER_PORT);

    if (bind(server_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("Bind failed");
        close(server_fd);
        return 1;
    }

    // Listen for connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        close(server_fd);
        return 1;
    }

    printf("Library server running on port %d\n", SERVER_PORT);
    printf("Waiting for client connections...\n");

    while (1) {
        client_fd = accept(server_fd, (struct sockaddr *)&addr, &addrlen);
        if (client_fd < 0) {
            perror("Accept failed");
            continue;
        }

        printf("New client connected\n");

        pthread_t tid;
        int *pclient = malloc(sizeof(int));
        if (pclient == NULL) {
            close(client_fd);
            continue;
        }

        *pclient = client_fd;

        if (pthread_create(&tid, NULL, client_handler, pclient) != 0) {
            perror("Thread creation failed");
            close(client_fd);
            free(pclient);
            continue;
        }

        pthread_detach(tid);
    }

    close(server_fd);
    pthread_mutex_destroy(&file_mutex);
    return 0;
}

void *client_handler(void *arg) {
    int client_fd = *(int *)arg;
    free(arg);

    Request req;
    Response res;
    ssize_t n;

    printf("Client handler started for socket %d\n", client_fd);

    while ((n = recv(client_fd, &req, sizeof(req), 0)) > 0) {
        memset(&res, 0, sizeof(res));
        res.status = -1; // Default to error

        printf("Received request: operation = %d\n", req.op);

        // Lock file operations for thread safety
        pthread_mutex_lock(&file_mutex);

        switch (req.op) {
            case OP_SIGN_IN:
                res.status = handle_sign_in(req.payload, res.payload);
                break;

            case OP_SIGN_UP:
                res.status = handle_sign_up(req.payload, res.payload);
                break;

            case OP_EDIT_PROFILE:
                res.status = handle_edit_profile(req.payload, res.payload);
                break;

            case OP_CHANGE_PASSWORD:
                res.status = handle_change_password(req.payload, res.payload);
                break;

            case OP_FIND_BOOKS:
                res.status = handle_find_books(req.payload, res.payload);
                break;

            case OP_CHECK_AVAILABILITY:
                res.status = handle_check_availability(req.payload, res.payload);
                break;

            case OP_LIST_ISSUED_BOOKS:
                res.status = handle_list_issued_books(req.payload, res.payload);
                break;

            case OP_PAYMENT_HISTORY:
                res.status = handle_payment_history(req.payload, res.payload);
                break;

            case OP_ADD_BOOK:
                res.status = handle_add_book(req.payload, res.payload);
                break;

            case OP_ADD_BOOK_COPY:
                res.status = handle_add_book_copy(req.payload, res.payload);
                break;

            case OP_ISSUE_BOOK:
                res.status = handle_issue_book(req.payload, res.payload);
                break;

            case OP_RETURN_BOOK:
                res.status = handle_return_book(req.payload, res.payload);
                break;

            case OP_LIST_ALL_ISSUED:
                res.status = handle_list_all_issued(req.payload, res.payload);
                break;

            case OP_TAKE_PAYMENT:
                res.status = handle_take_payment(req.payload, res.payload);
                break;

            case OP_LIST_USERS:
                res.status = handle_list_users(req.payload, res.payload);
                break;

            case OP_SUBJECTWISE_REPORT:
                res.status = handle_subjectwise_report(req.payload, res.payload);
                break;

            case OP_BOOKWISE_REPORT:
                res.status = handle_bookwise_report(req.payload, res.payload);
                break;

            case OP_COLLECTION_REPORT:
                res.status = handle_collection_report(req.payload, res.payload);
                break;

            case OP_APPOINT_LIBRARIAN:
                res.status = handle_appoint_librarian(req.payload, res.payload);
                break;

            default:
                res.status = -1;
                strcpy(res.payload, "Unknown operation");
        }

        pthread_mutex_unlock(&file_mutex);

        // Send response back to client
        if (send(client_fd, &res, sizeof(res), 0) < 0) {
            perror("Send response failed");
            break;
        }

        printf("Response sent: status = %d\n", res.status);
    }

    if (n == 0) {
        printf("Client disconnected\n");
    } else if (n < 0) {
        perror("Receive failed");
    }

    close(client_fd);
    return NULL;
}

// Implementation of handler functions

int handle_sign_in(const char *payload, char *response) {
    char email[128], password[128];

    // Parse payload: email|password
    if (sscanf(payload, "%127[^|]|%127s", email, password) != 2) {
        strcpy(response, "Invalid request format");
        return -1;
    }

    // Check for admin login
    if (strcmp(email, "admin@gmail.com") == 0 && strcmp(password, "admin") == 0) {
        snprintf(response, MAX_PAYLOAD_SIZE, "0|Admin|admin@gmail.com|owner");
        return 0;
    }

    // Check regular user login
    Member *member = member_sign_in(email, password);
    if (member) {
        snprintf(response, MAX_PAYLOAD_SIZE, "%d|%s|%s|%s", 
                member->id, member->name, member->email, member->role);
        return 0;
    } else {
        strcpy(response, "Invalid email or password");
        return -1;
    }
}

int handle_sign_up(const char *payload, char *response) {
    char name[128], email[128], phone[128], password[128];

    // Parse payload: name|email|phone|password
    if (sscanf(payload, "%127[^|]|%127[^|]|%127[^|]|%127s", name, email, phone, password) != 4) {
        strcpy(response, "Invalid request format");
        return -1;
    }

    // Check if email already exists
    if (member_find_by_email(email) != NULL) {
        strcpy(response, "Email already exists");
        return -1;
    }

    Member new_member = member_new(0, name, email, phone, password, "member");
    if (member_sign_up(&new_member) == 0) {
        strcpy(response, "Registration successful");
        return 0;
    } else {
        strcpy(response, "Registration failed");
        return -1;
    }
}

int handle_edit_profile(const char *payload, char *response) {
    int user_id;
    char new_email[128], new_phone[128];

    // Parse payload: user_id|new_email|new_phone
    if (sscanf(payload, "%d|%127[^|]|%127s", &user_id, new_email, new_phone) != 3) {
        strcpy(response, "Invalid request format");
        return -1;
    }

    Member *member = member_find_by_id(user_id);
    if (!member) {
        strcpy(response, "User not found");
        return -1;
    }

    if (member_edit_profile(member, new_email, new_phone) == 0) {
        strcpy(response, "Profile updated successfully");
        return 0;
    } else {
        strcpy(response, "Profile update failed");
        return -1;
    }
}

int handle_change_password(const char *payload, char *response) {
    int user_id;
    char new_password[128];

    // Parse payload: user_id|new_password
    if (sscanf(payload, "%d|%127s", &user_id, new_password) != 2) {
        strcpy(response, "Invalid request format");
        return -1;
    }

    Member *member = member_find_by_id(user_id);
    if (!member) {
        strcpy(response, "User not found");
        return -1;
    }

    if (member_change_password(member, new_password) == 0) {
        strcpy(response, "Password updated successfully");
        return 0;
    } else {
        strcpy(response, "Password update failed");
        return -1;
    }
}

int handle_find_books(const char *payload, char *response) {
    Book books[50];
    int count = book_find_by_name(payload, books, 50);

    if (count > 0) {
        char temp[1024];
        strcpy(response, "ID    Name                                    Author                  Subject\n");
        strcat(response, "---   ----                                    ------                  -------\n");

        for (int i = 0; i < count && strlen(response) < MAX_PAYLOAD_SIZE - 200; i++) {
            snprintf(temp, sizeof(temp), "%-5d %-40.40s %-20.20s %-20.20s\n",
                    books[i].id, books[i].name, books[i].author, books[i].subject);
            strcat(response, temp);
        }
        return count;
    } else {
        strcpy(response, "No books found");
        return 0;
    }
}

int handle_check_availability(const char *payload, char *response) {
    int book_id = atoi(payload);
    BookCopy copies[20];
    int count = book_get_available_copies(book_id, copies, 20);

    if (count > 0) {
        char temp[256];
        snprintf(response, MAX_PAYLOAD_SIZE, "Available copies: %d\n", count);
        strcat(response, "Copy ID  Rack    Status\n");
        strcat(response, "-------  ----    ------\n");

        for (int i = 0; i < count && strlen(response) < MAX_PAYLOAD_SIZE - 100; i++) {
            snprintf(temp, sizeof(temp), "%-8d %-8d %-8s\n", 
                    copies[i].id, copies[i].rack, copies[i].status);
            strcat(response, temp);
        }
        return count;
    } else {
        strcpy(response, "No available copies found");
        return 0;
    }
}

int handle_list_issued_books(const char *payload, char *response) {
    int user_id = atoi(payload);
    IssueRecord issues[20];
    int count = get_issued_books(user_id, issues, 20);

    if (count > 0) {
        char temp[256];
        strcpy(response, "Issue ID Copy ID  Issued Date          Due Date\n");
        strcat(response, "-------- -------  -------------------  -------------------\n");

        for (int i = 0; i < count && strlen(response) < MAX_PAYLOAD_SIZE - 200; i++) {
            char issued_str[20], due_str[20];
            strftime(issued_str, sizeof(issued_str), "%Y-%m-%d", localtime(&issues[i].issued));
            strftime(due_str, sizeof(due_str), "%Y-%m-%d", localtime(&issues[i].returndue));

            snprintf(temp, sizeof(temp), "%-8d %-8d %-20s %-20s\n",
                    issues[i].id, issues[i].copyid, issued_str, due_str);
            strcat(response, temp);
        }
        return count;
    } else {
        strcpy(response, "No issued books found");
        return 0;
    }
}

int handle_payment_history(const char *payload, char *response) {
    int user_id = atoi(payload);
    Payment payments[50];
    int count = payment_find_by_member(user_id, "all", payments, 50);

    if (count > 0) {
        char temp[256];
        strcpy(response, "Pay ID   Amount   Type       Date\n");
        strcat(response, "------   ------   ----       ----\n");

        for (int i = 0; i < count && strlen(response) < MAX_PAYLOAD_SIZE - 200; i++) {
            char date_str[20];
            strftime(date_str, sizeof(date_str), "%Y-%m-%d", localtime(&payments[i].txtime));

            snprintf(temp, sizeof(temp), "%-8d %-8.2f %-10s %-15s\n",
                    payments[i].id, payments[i].amount, payments[i].type, date_str);
            strcat(response, temp);
        }
        return count;
    } else {
        strcpy(response, "No payment history found");
        return 0;
    }
}

int handle_add_book(const char *payload, char *response) {
    char name[128], author[128], subject[128], isbn[128];
    double price;

    // Parse payload: name|author|subject|price|isbn
    if (sscanf(payload, "%127[^|]|%127[^|]|%127[^|]|%lf|%127s", 
               name, author, subject, &price, isbn) != 5) {
        strcpy(response, "Invalid request format");
        return -1;
    }

    Book book = book_new(0, name, author, subject, price, isbn);
    if (book_add_new(&book) == 0) {
        strcpy(response, "Book added successfully");
        return 0;
    } else {
        strcpy(response, "Failed to add book");
        return -1;
    }
}

int handle_add_book_copy(const char *payload, char *response) {
    int book_id, rack;

    // Parse payload: book_id|rack
    if (sscanf(payload, "%d|%d", &book_id, &rack) != 2) {
        strcpy(response, "Invalid request format");
        return -1;
    }

    // Check if book exists
    Book *book = book_find_by_id(book_id);
    if (!book) {
        strcpy(response, "Book not found");
        return -1;
    }

    BookCopy copy = book_copy_new(0, book_id, rack, "available");
    if (book_copy_add_new(&copy) == 0) {
        strcpy(response, "Book copy added successfully");
        return 0;
    } else {
        strcpy(response, "Failed to add book copy");
        return -1;
    }
}

int handle_issue_book(const char *payload, char *response) {
    int member_id, book_id;

    // Parse payload: member_id|book_id
    if (sscanf(payload, "%d|%d", &member_id, &book_id) != 2) {
        strcpy(response, "Invalid request format");
        return -1;
    }

    // Check if member exists and has paid fees
    if (!member_is_paid(member_id)) {
        strcpy(response, "Member fee is not paid");
        return -1;
    }

    int result = book_issue(book_id, member_id);
    if (result == -1) {
        strcpy(response, "Book not available");
        return -1;
    } else if (result == 0) {
        strcpy(response, "Book issued successfully");
        return 0;
    } else {
        strcpy(response, "Book issue failed");
        return -1;
    }
}

int handle_return_book(const char *payload, char *response) {
    int issue_id = atoi(payload);

    IssueRecord *issue = book_return(issue_id);
    if (issue) {
        if (issue->fine > 0) {
            // Record fine payment automatically
            Payment fine_payment = payment_new(0, issue->memberid, issue->fine, "fine", time(NULL), 0);
            payment_add_new(&fine_payment);

            snprintf(response, MAX_PAYLOAD_SIZE, 
                    "Book returned successfully. Fine amount: %.2f recorded.", issue->fine);
        } else {
            strcpy(response, "Book returned successfully. No fine.");
        }
        return 0;
    } else {
        strcpy(response, "Book return failed or issue record not found");
        return -1;
    }
}

int handle_list_all_issued(const char *payload, char *response) {
    (void)payload; // Suppress unused parameter warning
    IssueRecord issues[100];
    int count = get_issued_books(0, issues, 100); // 0 means all members

    if (count > 0) {
        char temp[256];
        strcpy(response, "Issue ID Member ID Copy ID  Issued Date          Due Date\n");
        strcat(response, "-------- --------- -------  -------------------  -------------------\n");

        for (int i = 0; i < count && strlen(response) < MAX_PAYLOAD_SIZE - 300; i++) {
            char issued_str[20], due_str[20];
            strftime(issued_str, sizeof(issued_str), "%Y-%m-%d", localtime(&issues[i].issued));
            strftime(due_str, sizeof(due_str), "%Y-%m-%d", localtime(&issues[i].returndue));

            snprintf(temp, sizeof(temp), "%-8d %-9d %-8d %-20s %-20s\n",
                    issues[i].id, issues[i].memberid, issues[i].copyid, issued_str, due_str);
            strcat(response, temp);
        }
        return count;
    } else {
        strcpy(response, "No issued books found");
        return 0;
    }
}

int handle_take_payment(const char *payload, char *response) {
    int user_id;
    char type[32];
    double amount;

    // Parse payload: user_id|type|amount
    if (sscanf(payload, "%d|%31[^|]|%lf", &user_id, type, &amount) != 3) {
        strcpy(response, "Invalid request format");
        return -1;
    }

    Payment payment = payment_new(0, user_id, amount, type, time(NULL), 0);
    if (payment_add_new(&payment) == 0) {
        strcpy(response, "Payment recorded successfully");
        return 0;
    } else {
        strcpy(response, "Payment recording failed");
        return -1;
    }
}

int handle_list_users(const char *payload, char *response) {
    (void)payload; // Suppress unused parameter warning
    Member members[100];
    int count = member_find_all(members, 100);

    if (count > 0) {
        char temp[256];
        strcpy(response, "ID    Name                          Email                         Phone           Role\n");
        strcat(response, "---   ----                          -----                         -----           ----\n");

        for (int i = 0; i < count && strlen(response) < MAX_PAYLOAD_SIZE - 300; i++) {
            snprintf(temp, sizeof(temp), "%-5d %-30.30s %-30.30s %-15s %-12s\n",
                    members[i].id, members[i].name, members[i].email,
                    members[i].phone, members[i].role);
            strcat(response, temp);
        }
        return count;
    } else {
        strcpy(response, "No users found");
        return 0;
    }
}

int handle_subjectwise_report(const char *payload, char *response) {
    (void)payload; // Suppress unused parameter warning
    SubjectReport reports[50];
    int count = subjectwise_copies_report(reports, 50);

    if (count > 0) {
        char temp[256];
        strcpy(response, "Subject                        Copies Count\n");
        strcat(response, "-------                        ------------\n");

        for (int i = 0; i < count && strlen(response) < MAX_PAYLOAD_SIZE - 200; i++) {
            snprintf(temp, sizeof(temp), "%-30s %d\n", reports[i].subject, reports[i].count);
            strcat(response, temp);
        }
        return count;
    } else {
        strcpy(response, "No subject data found");
        return 0;
    }
}

int handle_bookwise_report(const char *payload, char *response) {
    (void)payload; // Suppress unused parameter warning
    BookwiseReport reports[100];
    int count = bookwise_copies_report(reports, 100);

    if (count > 0) {
        char temp[256];
        strcpy(response, "ID    Book Name                            Available Issued Total\n");
        strcat(response, "---   ---------                            --------- ------ -----\n");

        for (int i = 0; i < count && strlen(response) < MAX_PAYLOAD_SIZE - 300; i++) {
            snprintf(temp, sizeof(temp), "%-5d %-40.40s %-9d %-6d %-5d\n",
                    reports[i].id, reports[i].name,
                    reports[i].available, reports[i].issued, reports[i].total_count);
            strcat(response, temp);
        }
        return count;
    } else {
        strcpy(response, "No book data found");
        return 0;
    }
}

int handle_collection_report(const char *payload, char *response) {
    time_t start, end;

    // Parse payload: start_time|end_time
    if (sscanf(payload, "%ld|%ld", &start, &end) != 2) {
        strcpy(response, "Invalid request format");
        return -1;
    }

    CollectionReport reports[10];
    int count = daterange_fees_fine_collection(start, end, reports, 10);

    if (count > 0) {
        char temp[256];
        strcpy(response, "Type            Amount\n");
        strcat(response, "----            ------\n");

        double total = 0.0;
        for (int i = 0; i < count; i++) {
            snprintf(temp, sizeof(temp), "%-15s %.2f\n", reports[i].type, reports[i].amount);
            strcat(response, temp);
            total += reports[i].amount;
        }

        snprintf(temp, sizeof(temp), "%-15s %.2f\n", "TOTAL", total);
        strcat(response, temp);
        return count;
    } else {
        strcpy(response, "No collection data found for the specified period");
        return 0;
    }
}

int handle_appoint_librarian(const char *payload, char *response) {
    char name[128], email[128], phone[128], password[128];

    // Parse payload: name|email|phone|password
    if (sscanf(payload, "%127[^|]|%127[^|]|%127[^|]|%127s", name, email, phone, password) != 4) {
        strcpy(response, "Invalid request format");
        return -1;
    }

    // Check if email already exists
    if (member_find_by_email(email) != NULL) {
        strcpy(response, "Email already exists");
        return -1;
    }

    Member new_member = member_new(0, name, email, phone, password, "librarian");
    if (member_sign_up(&new_member) == 0) {
        strcpy(response, "Librarian appointed successfully");
        return 0;
    } else {
        strcpy(response, "Librarian appointment failed");
        return -1;
    }
}