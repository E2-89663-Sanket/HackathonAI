#ifndef ISSUERECORD_H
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

#endif // ISSUERECORD_H