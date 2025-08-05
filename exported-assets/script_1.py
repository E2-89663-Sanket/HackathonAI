# Create all the missing header files

# config.h
config_h_content = '''#ifndef CONFIG_H
#define CONFIG_H

typedef struct {
    char appname[64];
    int rack_count;
    int max_issue_count;
    double fine_per_day;
    int borrow_duration_days;
} Config;

extern Config cfg;

void config_init(void);

#endif // CONFIG_H'''

with open('config.h', 'w') as f:
    f.write(config_h_content)

# fileutil.h
fileutil_h_content = '''#ifndef FILEUTIL_H
#define FILEUTIL_H

#include <stddef.h>

int file_exists(const char *filename);
int create_file_if_not_exists(const char *filename);
int get_file_record_count(const char *filename, size_t record_size);
int get_next_id(const char *filename, size_t record_size);

int read_record(const char *filename, int id, void *record, size_t record_size);
int write_record(const char *filename, const void *record, size_t record_size);
int update_record(const char *filename, int id, const void *record, size_t record_size);

int find_records(const char *filename, void *records, int max_records,
                size_t record_size, int (*match_func)(const void *record, const void *criteria),
                const void *criteria);

void clear_screen(void);
void wait_for_input(void);

#endif // FILEUTIL_H'''

with open('fileutil.h', 'w') as f:
    f.write(fileutil_h_content)

# books.h
books_h_content = '''#ifndef BOOKS_H
#define BOOKS_H

#include "types.h"

Book book_new(int id, const char *name, const char *author, const char *subject,
              double price, const char *isbn);
BookCopy book_copy_new(int id, int bookid, int rack, const char *status);

int book_add_new(const Book *book);
Book *book_find_by_id(int book_id);
int book_find_by_name(const char *name, Book *books, int max_books);
int book_update(const Book *book);

int book_copy_add_new(const BookCopy *copy);
BookCopy *book_copy_find_by_id(int copy_id);
int book_copy_update(const BookCopy *copy);
int book_get_available_copies(int book_id, BookCopy *copies, int max_copies);
int book_copy_change_rack(BookCopy *copy, int new_rack);

#endif // BOOKS_H'''

with open('books.h', 'w') as f:
    f.write(books_h_content)

# members.h
members_h_content = '''#ifndef MEMBERS_H
#define MEMBERS_H

#include "types.h"

Member member_new(int id, const char *name, const char *email, const char *phone,
                  const char *passwd, const char *role);

int member_sign_up(const Member *member);
Member *member_find_by_email(const char *email);
Member *member_sign_in(const char *email, const char *passwd);
Member *member_find_by_id(int member_id);
int member_update(const Member *member);
int member_change_password(Member *member, const char *new_password);
int member_edit_profile(Member *member, const char *new_email, const char *new_phone);
int member_find_all(Member *members, int max_members);
int member_is_paid(int member_id);

#endif // MEMBERS_H'''

with open('members.h', 'w') as f:
    f.write(members_h_content)

# issuerecord.h
issuerecord_h_content = '''#ifndef ISSUERECORD_H
#define ISSUERECORD_H

#include "types.h"

IssueRecord issue_record_new(int id, int copy_id, int member_id, time_t issued,
                            time_t return_due, time_t returned, double fine);

int issue_record_add_new(const IssueRecord *issue);
IssueRecord *issue_record_find_by_id(int issue_id);
int issue_record_update(const IssueRecord *issue);

int book_issue(int book_id, int member_id);
IssueRecord *book_return(int issue_record_id);
int get_issued_books(int member_id, IssueRecord *issues, int max_issues);

#endif // ISSUERECORD_H'''

with open('issuerecord.h', 'w') as f:
    f.write(issuerecord_h_content)

# payment.h
payment_h_content = '''#ifndef PAYMENT_H
#define PAYMENT_H

#include "types.h"

Payment payment_new(int id, int member_id, double amount, const char *type,
                   time_t tx_time, time_t due_date);

int payment_add_new(const Payment *payment);
Payment *payment_find_by_id(int payment_id);
int payment_update(const Payment *payment);
int payment_find_by_member(int member_id, const char *type, Payment *payments, int max_payments);
Payment *payment_find_last_paid(int member_id, const char *type);

#endif // PAYMENT_H'''

with open('payment.h', 'w') as f:
    f.write(payment_h_content)

# reports.h
reports_h_content = '''#ifndef REPORTS_H
#define REPORTS_H

#include "types.h"

int subjectwise_copies_report(SubjectReport *reports, int max_reports);
int bookwise_copies_report(BookwiseReport *reports, int max_reports);
int daterange_fees_fine_collection(time_t start, time_t end, CollectionReport *reports, int max_reports);

void print_subjectwise_report(void);
void print_bookwise_report(void);
void print_collection_report(time_t start, time_t end);

#endif // REPORTS_H'''

with open('reports.h', 'w') as f:
    f.write(reports_h_content)

print("Created all header files: config.h, fileutil.h, books.h, members.h, issuerecord.h, payment.h, reports.h")