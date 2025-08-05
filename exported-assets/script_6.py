# Fix issuerecord.c with proper includes
issuerecord_c_content = '''#include "issuerecord.h"
#include "fileutil.h"
#include "config.h"
#include "books.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

IssueRecord issue_record_new(int id, int copy_id, int member_id, time_t issued,
                            time_t return_due, time_t returned, double fine)
{
    IssueRecord issue = {0};
    issue.id = id;
    issue.copyid = copy_id;
    issue.memberid = member_id;
    issue.issued = issued ? issued : time(NULL);
    issue.returndue = return_due;
    issue.returned = returned;
    issue.fine = fine;
    return issue;
}

int issue_record_add_new(const IssueRecord *issue)
{
    IssueRecord new_issue = *issue;
    new_issue.id = get_next_id(ISSUES_FILE, sizeof(IssueRecord));
    return write_record(ISSUES_FILE, &new_issue, sizeof(IssueRecord));
}

IssueRecord *issue_record_find_by_id(int issue_id)
{
    static IssueRecord issue;
    if (read_record(ISSUES_FILE, issue_id, &issue, sizeof(IssueRecord)) == 0)
    {
        return &issue;
    }
    return NULL;
}

int issue_record_update(const IssueRecord *issue)
{
    return update_record(ISSUES_FILE, issue->id, issue, sizeof(IssueRecord));
}

int book_issue(int book_id, int member_id)
{
    BookCopy available_copies[10];
    int copy_count = book_get_available_copies(book_id, available_copies, 10);
    
    if (copy_count == 0)
        return -1; // No available copies
    
    // Update the first available copy to 'issued'
    BookCopy *copy = &available_copies[0];
    strcpy(copy->status, "issued");
    if (book_copy_update(copy) != 0)
        return 1; // Update failed
    
    // Create issue record
    time_t now = time(NULL);
    time_t due = now + (cfg.borrow_duration_days * 24 * 3600);
    IssueRecord issue = issue_record_new(0, copy->id, member_id, now, due, 0, 0.0);
    
    return issue_record_add_new(&issue);
}

IssueRecord *book_return(int issue_record_id)
{
    static IssueRecord issue;
    if (read_record(ISSUES_FILE, issue_record_id, &issue, sizeof(IssueRecord)) != 0)
    {
        return NULL;
    }
    
    issue.returned = time(NULL);
    
    // Calculate fine if overdue
    if (issue.returned > issue.returndue)
    {
        int days_late = (issue.returned - issue.returndue) / (24 * 3600);
        issue.fine = days_late * cfg.fine_per_day;
    }
    
    // Update issue record
    if (issue_record_update(&issue) != 0)
        return NULL;
    
    // Update book copy status to available
    BookCopy *copy = book_copy_find_by_id(issue.copyid);
    if (copy)
    {
        strcpy(copy->status, "available");
        book_copy_update(copy);
    }
    
    return &issue;
}

// Helper function for issued books matching
static int match_issued_by_member(const void *record, const void *criteria)
{
    const IssueRecord *issue = (const IssueRecord *)record;
    int memberid = *(const int *)criteria;
    return (issue->memberid == memberid && issue->returned == 0);
}

static int match_issued_by_any_member(const void *record, const void *criteria)
{
    (void)criteria;
    const IssueRecord *issue = (const IssueRecord *)record;
    return issue->returned == 0;
}

int get_issued_books(int member_id, IssueRecord *issues, int max_issues)
{
    if (member_id > 0)
        return find_records(ISSUES_FILE, issues, max_issues, sizeof(IssueRecord),
                           match_issued_by_member, &member_id);
    else
        return find_records(ISSUES_FILE, issues, max_issues, sizeof(IssueRecord),
                           match_issued_by_any_member, NULL);
}'''

with open('issuerecord.c', 'w') as f:
    f.write(issuerecord_c_content)

print("Fixed issuerecord.c with proper includes")