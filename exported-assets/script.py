# Create the missing header files with proper includes

# First, let's create types.h
types_h_content = '''#ifndef TYPES_H
#define TYPES_H

#include <time.h>

#define MAX_NAME_LEN 128
#define MAX_EMAIL_LEN 128
#define MAX_PHONE_LEN 32
#define MAX_PASSWD_LEN 128
#define MAX_ROLE_LEN 32
#define MAX_SUBJECT_LEN 64
#define MAX_ISBN_LEN 32
#define MAX_STATUS_LEN 16
#define MAX_TYPE_LEN 16

#define MEMBERS_FILE "data/members.dat"
#define BOOKS_FILE "data/books.dat"
#define COPIES_FILE "data/copies.dat"
#define ISSUES_FILE "data/issues.dat"
#define PAYMENTS_FILE "data/payments.dat"

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
    char phone[MAX_PHONE_LEN];
    char passwd[MAX_PASSWD_LEN];
    char role[MAX_ROLE_LEN];
} Member;

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    char author[MAX_NAME_LEN];
    char subject[MAX_SUBJECT_LEN];
    double price;
    char isbn[MAX_ISBN_LEN];
} Book;

typedef struct {
    int id;
    int bookid;
    int rack;
    char status[MAX_STATUS_LEN];
} BookCopy;

typedef struct {
    int id;
    int copyid;
    int memberid;
    time_t issued;
    time_t returndue;
    time_t returned;
    double fine;
} IssueRecord;

typedef struct {
    int id;
    int memberid;
    double amount;
    char type[MAX_TYPE_LEN];
    time_t txtime;
    time_t duedate;
} Payment;

typedef struct {
    char subject[MAX_SUBJECT_LEN];
    int count;
} SubjectReport;

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    int available;
    int issued;
    int total_count;
} BookwiseReport;

typedef struct {
    char type[MAX_TYPE_LEN];
    double amount;
} CollectionReport;

#endif // TYPES_H'''

with open('types.h', 'w') as f:
    f.write(types_h_content)

print("Created types.h")