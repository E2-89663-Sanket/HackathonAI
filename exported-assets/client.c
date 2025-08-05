#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>
#include "protocol.h"

// Maximum lengths for various fields
#define MAX_NAME_LEN 128
#define MAX_EMAIL_LEN 128
#define MAX_PHONE_LEN 32
#define MAX_PASSWD_LEN 128

// Global variables
int sockfd = -1;
typedef struct {
    int user_id;
    char role[16];
    char name[64];
    char email[64];
    int authenticated;
} UserSession;

UserSession current_user = {0};

// Function prototypes
int connect_to_server(void);
void disconnect_from_server(void);
int send_request(Request *req, Response *res);
void clear_screen(void);
void wait_for_input(void);
int get_int_input(const char *prompt);
double get_double_input(const char *prompt);
void get_string_input(const char *prompt, char *buffer, int max_len);
time_t get_date_input(const char *prompt);

// Menu functions
void main_menu(void);
void sign_in(void);
void sign_up(void);
void member_menu(void);
void librarian_menu(void);
void owner_menu(void);

// Operation functions
void edit_profile(void);
void change_password(void);
void find_books(void);
void check_book_availability(void);
void list_issued_books(void);
void payment_history(void);
void add_book(void);
void add_book_copy(void);
void issue_book(void);
void return_book(void);
void list_all_issued_books(void);
void take_payment(void);
void list_all_users(void);
void subjectwise_report(void);
void bookwise_report(void);
void collection_report(void);
void appoint_librarian(void);

int main(void) {
    printf("Welcome to Library Management System Client\n");
    printf("Connecting to server...\n");

    if (connect_to_server() != 0) {
        printf("Failed to connect to server. Exiting.\n");
        return 1;
    }

    printf("Connected to server successfully!\n");

    while (1) {
        if (current_user.authenticated) {
            if (strcmp(current_user.role, "owner") == 0) {
                owner_menu();
            } else if (strcmp(current_user.role, "librarian") == 0) {
                librarian_menu();
            } else {
                member_menu();
            }
        } else {
            main_menu();
        }
    }

    disconnect_from_server();
    return 0;
}

int connect_to_server(void) {
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return -1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER_PORT);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Connection failed");
        close(sockfd);
        return -1;
    }

    return 0;
}

void disconnect_from_server(void) {
    if (sockfd >= 0) {
        close(sockfd);
        sockfd = -1;
    }
}

int send_request(Request *req, Response *res) {
    if (sockfd < 0) {
        printf("Not connected to server\n");
        return -1;
    }

    // Send request
    if (send(sockfd, req, sizeof(Request), 0) < 0) {
        perror("Send failed");
        return -1;
    }

    // Receive response
    if (recv(sockfd, res, sizeof(Response), 0) < 0) {
        perror("Receive failed");
        return -1;
    }

    return 0;
}

void main_menu(void) {
    clear_screen();
    printf("\n\n=== Library Management System ===\n");
    printf("0. Exit\n");
    printf("1. Sign In\n");
    printf("2. Sign Up\n");

    int choice = get_int_input("Enter choice: ");

    switch (choice) {
        case 0:
            printf("Thank you for using Library Management System!\n");
            disconnect_from_server();
            exit(0);
        case 1:
            sign_in();
            break;
        case 2:
            sign_up();
            break;
        default:
            printf("Invalid option.\n");
            wait_for_input();
    }
}

void sign_in(void) {
    Request req = {0};
    Response res = {0};
    char email[128], password[128];

    get_string_input("Email: ", email, sizeof(email));
    get_string_input("Password: ", password, sizeof(password));

    req.op = OP_SIGN_IN;
    snprintf(req.payload, sizeof(req.payload), "%s|%s", email, password);

    if (send_request(&req, &res) == 0) {
        if (res.status == 0) {
            printf("Sign in successful!\n");

            // Parse user information from response
            char *token = strtok(res.payload, "|");
            if (token) current_user.user_id = atoi(token);

            token = strtok(NULL, "|");
            if (token) strncpy(current_user.name, token, sizeof(current_user.name) - 1);

            token = strtok(NULL, "|");
            if (token) strncpy(current_user.email, token, sizeof(current_user.email) - 1);

            token = strtok(NULL, "|");
            if (token) strncpy(current_user.role, token, sizeof(current_user.role) - 1);

            current_user.authenticated = 1;

            printf("Welcome %s! Role: %s\n", current_user.name, current_user.role);
        } else {
            printf("Error: %s\n", res.payload);
        }
    } else {
        printf("Communication error with server\n");
    }

    wait_for_input();
}

void sign_up(void) {
    Request req = {0};
    Response res = {0};
    char name[128], email[128], phone[128], password[128];

    printf("Enter member information:\n");
    get_string_input("Name: ", name, sizeof(name));
    get_string_input("Email: ", email, sizeof(email));
    get_string_input("Phone: ", phone, sizeof(phone));
    get_string_input("Password: ", password, sizeof(password));

    req.op = OP_SIGN_UP;
    snprintf(req.payload, sizeof(req.payload), "%s|%s|%s|%s", name, email, phone, password);

    if (send_request(&req, &res) == 0) {
        if (res.status == 0) {
            printf("User registered successfully.\n");
        } else {
            printf("Error: %s\n", res.payload);
        }
    } else {
        printf("Communication error with server\n");
    }

    wait_for_input();
}

void member_menu(void) {
    while (1) {
        clear_screen();
        printf("\n\n=== Member Area - Welcome %s ===\n", current_user.name);
        printf("0. Sign Out\n");
        printf("1. Edit Profile\n");
        printf("2. Change Password\n");
        printf("3. Find Book by Name\n");
        printf("4. Check Book Availability\n");
        printf("5. List Issued Books\n");
        printf("6. Payment History\n");

        int choice = get_int_input("Enter choice: ");

        switch (choice) {
            case 0:
                current_user.authenticated = 0;
                return;
            case 1:
                edit_profile();
                break;
            case 2:
                change_password();
                break;
            case 3:
                find_books();
                break;
            case 4:
                check_book_availability();
                break;
            case 5:
                list_issued_books();
                break;
            case 6:
                payment_history();
                break;
            default:
                printf("Invalid option.\n");
                wait_for_input();
        }
    }
}

void librarian_menu(void) {
    while (1) {
        clear_screen();
        printf("\n\n=== Librarian Area - Welcome %s ===\n", current_user.name);
        printf("0. Sign Out\n1. Edit Profile\n2. Change Password\n");
        printf("3. Find Book by Name\n4. Check Book Availability\n");
        printf("5. Add New Book\n6. Add New Copy\n7. Issue Book Copy\n");
        printf("8. Return Book Copy\n9. List Issued Books\n10. Add Member\n");
        printf("11. Take Payment\n12. Payment History\n13. List All Users\n");

        int choice = get_int_input("Enter choice: ");

        switch (choice) {
            case 0:
                current_user.authenticated = 0;
                return;
            case 1:
                edit_profile();
                break;
            case 2:
                change_password();
                break;
            case 3:
                find_books();
                break;
            case 4:
                check_book_availability();
                break;
            case 5:
                add_book();
                break;
            case 6:
                add_book_copy();
                break;
            case 7:
                issue_book();
                break;
            case 8:
                return_book();
                break;
            case 9:
                list_all_issued_books();
                break;
            case 10:
                sign_up();
                break;
            case 11:
                take_payment();
                break;
            case 12:
                payment_history();
                break;
            case 13:
                list_all_users();
                break;
            default:
                printf("Invalid option.\n");
                wait_for_input();
        }
    }
}

void owner_menu(void) {
    while (1) {
        clear_screen();
        printf("\n\n=== Owner Area - Welcome %s ===\n", current_user.name);
        printf("0. Sign Out\n");
        printf("1. Edit Profile\n");
        printf("2. Change Password\n");
        printf("3. Subjectwise Copies Report\n");
        printf("4. Bookwise Copies Report\n");
        printf("5. Fees/Fine Report\n");
        printf("6. Appoint Librarian\n");

        int choice = get_int_input("Enter choice: ");

        switch (choice) {
            case 0:
                current_user.authenticated = 0;
                return;
            case 1:
                edit_profile();
                break;
            case 2:
                change_password();
                break;
            case 3:
                subjectwise_report();
                break;
            case 4:
                bookwise_report();
                break;
            case 5:
                collection_report();
                break;
            case 6:
                appoint_librarian();
                break;
            default:
                printf("Invalid option.\n");
                wait_for_input();
        }
    }
}

// Implementation of operation functions
void edit_profile(void) {
    Request req = {0};
    Response res = {0};
    char new_email[128], new_phone[128];

    get_string_input("New email: ", new_email, sizeof(new_email));
    get_string_input("New phone: ", new_phone, sizeof(new_phone));

    req.op = OP_EDIT_PROFILE;
    snprintf(req.payload, sizeof(req.payload), "%d|%s|%s", current_user.user_id, new_email, new_phone);

    if (send_request(&req, &res) == 0) {
        if (res.status == 0) {
            printf("Profile updated successfully.\n");
            strncpy(current_user.email, new_email, sizeof(current_user.email) - 1);
        } else {
            printf("Error: %s\n", res.payload);
        }
    } else {
        printf("Communication error with server\n");
    }

    wait_for_input();
}

void change_password(void) {
    Request req = {0};
    Response res = {0};
    char new_password[128];

    get_string_input("New password: ", new_password, sizeof(new_password));

    req.op = OP_CHANGE_PASSWORD;
    snprintf(req.payload, sizeof(req.payload), "%d|%s", current_user.user_id, new_password);

    if (send_request(&req, &res) == 0) {
        if (res.status == 0) {
            printf("Password updated successfully.\n");
        } else {
            printf("Error: %s\n", res.payload);
        }
    } else {
        printf("Communication error with server\n");
    }

    wait_for_input();
}

void find_books(void) {
    Request req = {0};
    Response res = {0};
    char book_name[128];

    get_string_input("Book name: ", book_name, sizeof(book_name));

    req.op = OP_FIND_BOOKS;
    strncpy(req.payload, book_name, sizeof(req.payload) - 1);

    if (send_request(&req, &res) == 0) {
        if (res.status >= 0) {
            printf("\nFound books:\n");
            printf("%s\n", res.payload);
        } else {
            printf("Error: %s\n", res.payload);
        }
    } else {
        printf("Communication error with server\n");
    }

    wait_for_input();
}

void check_book_availability(void) {
    Request req = {0};
    Response res = {0};
    int book_id = get_int_input("Enter book ID: ");

    req.op = OP_CHECK_AVAILABILITY;
    snprintf(req.payload, sizeof(req.payload), "%d", book_id);

    if (send_request(&req, &res) == 0) {
        if (res.status >= 0) {
            printf("\nAvailability information:\n");
            printf("%s\n", res.payload);
        } else {
            printf("Error: %s\n", res.payload);
        }
    } else {
        printf("Communication error with server\n");
    }

    wait_for_input();
}

void list_issued_books(void) {
    Request req = {0};
    Response res = {0};

    req.op = OP_LIST_ISSUED_BOOKS;
    snprintf(req.payload, sizeof(req.payload), "%d", current_user.user_id);

    if (send_request(&req, &res) == 0) {
        if (res.status >= 0) {
            printf("\nIssued books:\n");
            printf("%s\n", res.payload);
        } else {
            printf("Error: %s\n", res.payload);
        }
    } else {
        printf("Communication error with server\n");
    }

    wait_for_input();
}

void payment_history(void) {
    Request req = {0};
    Response res = {0};

    req.op = OP_PAYMENT_HISTORY;
    snprintf(req.payload, sizeof(req.payload), "%d", current_user.user_id);

    if (send_request(&req, &res) == 0) {
        if (res.status >= 0) {
            printf("\nPayment history:\n");
            printf("%s\n", res.payload);
        } else {
            printf("Error: %s\n", res.payload);
        }
    } else {
        printf("Communication error with server\n");
    }

    wait_for_input();
}

// Librarian specific functions
void add_book(void) {
    Request req = {0};
    Response res = {0};
    char name[128], author[128], subject[128], isbn[128];
    double price;

    printf("Enter book information:\n");
    get_string_input("Name: ", name, sizeof(name));
    get_string_input("Author: ", author, sizeof(author));
    get_string_input("Subject: ", subject, sizeof(subject));
    price = get_double_input("Price: ");
    get_string_input("ISBN: ", isbn, sizeof(isbn));

    req.op = OP_ADD_BOOK;
    snprintf(req.payload, sizeof(req.payload), "%s|%s|%s|%.2f|%s", name, author, subject, price, isbn);

    if (send_request(&req, &res) == 0) {
        if (res.status == 0) {
            printf("Book added successfully.\n");
        } else {
            printf("Error: %s\n", res.payload);
        }
    } else {
        printf("Communication error with server\n");
    }

    wait_for_input();
}

void add_book_copy(void) {
    Request req = {0};
    Response res = {0};
    int book_id, rack;

    book_id = get_int_input("Enter book ID: ");
    rack = get_int_input("Enter rack number: ");

    req.op = OP_ADD_BOOK_COPY;
    snprintf(req.payload, sizeof(req.payload), "%d|%d", book_id, rack);

    if (send_request(&req, &res) == 0) {
        if (res.status == 0) {
            printf("Book copy added successfully.\n");
        } else {
            printf("Error: %s\n", res.payload);
        }
    } else {
        printf("Communication error with server\n");
    }

    wait_for_input();
}

void issue_book(void) {
    Request req = {0};
    Response res = {0};
    int member_id, book_id;

    member_id = get_int_input("Member ID: ");
    book_id = get_int_input("Book ID: ");

    req.op = OP_ISSUE_BOOK;
    snprintf(req.payload, sizeof(req.payload), "%d|%d", member_id, book_id);

    if (send_request(&req, &res) == 0) {
        if (res.status == 0) {
            printf("Book issued successfully.\n");
        } else {
            printf("Error: %s\n", res.payload);
        }
    } else {
        printf("Communication error with server\n");
    }

    wait_for_input();
}

void return_book(void) {
    Request req = {0};
    Response res = {0};
    int issue_id = get_int_input("Book issue ID: ");

    req.op = OP_RETURN_BOOK;
    snprintf(req.payload, sizeof(req.payload), "%d", issue_id);

    if (send_request(&req, &res) == 0) {
        if (res.status == 0) {
            printf("Book returned successfully.\n");
            printf("%s\n", res.payload);
        } else {
            printf("Error: %s\n", res.payload);
        }
    } else {
        printf("Communication error with server\n");
    }

    wait_for_input();
}

void list_all_issued_books(void) {
    Request req = {0};
    Response res = {0};

    req.op = OP_LIST_ALL_ISSUED;
    req.payload[0] = '\0'; // Empty payload

    if (send_request(&req, &res) == 0) {
        if (res.status >= 0) {
            printf("\nAll issued books:\n");
            printf("%s\n", res.payload);
        } else {
            printf("Error: %s\n", res.payload);
        }
    } else {
        printf("Communication error with server\n");
    }

    wait_for_input();
}

void take_payment(void) {
    Request req = {0};
    Response res = {0};
    int user_id;
    char type[32];
    double amount;

    user_id = get_int_input("Enter member ID: ");
    get_string_input("Payment type (fee/fine): ", type, sizeof(type));
    amount = get_double_input("Enter amount: ");

    req.op = OP_TAKE_PAYMENT;
    snprintf(req.payload, sizeof(req.payload), "%d|%s|%.2f", user_id, type, amount);

    if (send_request(&req, &res) == 0) {
        if (res.status == 0) {
            printf("Payment done successfully.\n");
        } else {
            printf("Error: %s\n", res.payload);
        }
    } else {
        printf("Communication error with server\n");
    }

    wait_for_input();
}

void list_all_users(void) {
    Request req = {0};
    Response res = {0};

    req.op = OP_LIST_USERS;
    req.payload[0] = '\0'; // Empty payload

    if (send_request(&req, &res) == 0) {
        if (res.status >= 0) {
            printf("\nAll users:\n");
            printf("%s\n", res.payload);
        } else {
            printf("Error: %s\n", res.payload);
        }
    } else {
        printf("Communication error with server\n");
    }

    wait_for_input();
}

// Owner specific functions
void subjectwise_report(void) {
    Request req = {0};
    Response res = {0};

    req.op = OP_SUBJECTWISE_REPORT;
    req.payload[0] = '\0'; // Empty payload

    if (send_request(&req, &res) == 0) {
        if (res.status >= 0) {
            printf("\nSubjectwise Copies Report:\n");
            printf("%s\n", res.payload);
        } else {
            printf("Error: %s\n", res.payload);
        }
    } else {
        printf("Communication error with server\n");
    }

    wait_for_input();
}

void bookwise_report(void) {
    Request req = {0};
    Response res = {0};

    req.op = OP_BOOKWISE_REPORT;
    req.payload[0] = '\0'; // Empty payload

    if (send_request(&req, &res) == 0) {
        if (res.status >= 0) {
            printf("\nBookwise Copies Report:\n");
            printf("%s\n", res.payload);
        } else {
            printf("Error: %s\n", res.payload);
        }
    } else {
        printf("Communication error with server\n");
    }

    wait_for_input();
}

void collection_report(void) {
    Request req = {0};
    Response res = {0};
    time_t start, end;

    start = get_date_input("From date");
    end = get_date_input("To date");

    req.op = OP_COLLECTION_REPORT;
    snprintf(req.payload, sizeof(req.payload), "%ld|%ld", start, end);

    if (send_request(&req, &res) == 0) {
        if (res.status >= 0) {
            printf("\nCollection Report:\n");
            printf("%s\n", res.payload);
        } else {
            printf("Error: %s\n", res.payload);
        }
    } else {
        printf("Communication error with server\n");
    }

    wait_for_input();
}

void appoint_librarian(void) {
    Request req = {0};
    Response res = {0};
    char name[128], email[128], phone[128], password[128];

    printf("Enter librarian information:\n");
    get_string_input("Name: ", name, sizeof(name));
    get_string_input("Email: ", email, sizeof(email));
    get_string_input("Phone: ", phone, sizeof(phone));
    get_string_input("Password: ", password, sizeof(password));

    req.op = OP_APPOINT_LIBRARIAN;
    snprintf(req.payload, sizeof(req.payload), "%s|%s|%s|%s", name, email, phone, password);

    if (send_request(&req, &res) == 0) {
        if (res.status == 0) {
            printf("Librarian registered successfully.\n");
        } else {
            printf("Error: %s\n", res.payload);
        }
    } else {
        printf("Communication error with server\n");
    }

    wait_for_input();
}

// Utility functions
void clear_screen(void) {
    printf("\033[2J\033[H");
}

void wait_for_input(void) {
    printf("Press Enter to continue...");
    while (getchar() != '\n');
}

int get_int_input(const char *prompt) {
    int value;
    printf("%s", prompt);
    scanf("%d", &value);
    while (getchar() != '\n'); // Clear input buffer
    return value;
}

double get_double_input(const char *prompt) {
    double value;
    printf("%s", prompt);
    scanf("%lf", &value);
    while (getchar() != '\n'); // Clear input buffer
    return value;
}

void get_string_input(const char *prompt, char *buffer, int max_len) {
    printf("%s", prompt);
    fgets(buffer, max_len, stdin);
    // Remove newline if present
    int len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    }
}

time_t get_date_input(const char *prompt) {
    struct tm tm = {0};
    printf("%s (dd-mm-yyyy): ", prompt);
    scanf("%d-%d-%d", &tm.tm_mday, &tm.tm_mon, &tm.tm_year);
    while (getchar() != '\n'); // Clear input buffer
    tm.tm_mon--; // Month is 0-based
    tm.tm_year -= 1900; // Year is from 1900
    return mktime(&tm);
}