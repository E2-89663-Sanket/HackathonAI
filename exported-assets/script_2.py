# Now let's fix the source files that are missing proper includes

# Fix members.c - it's missing the necessary includes
members_c_content = '''#include "members.h"
#include "fileutil.h"
#include "payment.h"
#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

Member member_new(int id, const char *name, const char *email, const char *phone,
                  const char *passwd, const char *role)
{
    Member member = {0};
    member.id = id;
    strncpy(member.name, name ? name : "", MAX_NAME_LEN - 1);
    strncpy(member.email, email ? email : "", MAX_EMAIL_LEN - 1);
    strncpy(member.phone, phone ? phone : "", MAX_PHONE_LEN - 1);
    strncpy(member.passwd, passwd ? passwd : "", MAX_PASSWD_LEN - 1);
    strncpy(member.role, role ? role : "member", MAX_ROLE_LEN - 1);
    return member;
}

int member_sign_up(const Member *member)
{
    Member new_member = *member;
    new_member.id = get_next_id(MEMBERS_FILE, sizeof(Member));
    return write_record(MEMBERS_FILE, &new_member, sizeof(Member));
}

// Helper function for email matching
static int match_by_email(const void *record, const void *criteria)
{
    const Member *member = (const Member *)record;
    const char *email = (const char *)criteria;
    return strcmp(member->email, email) == 0;
}

Member *member_find_by_email(const char *email)
{
    static Member found_member;
    int count = find_records(MEMBERS_FILE, &found_member, 1, sizeof(Member),
                            match_by_email, email);
    return (count > 0) ? &found_member : NULL;
}

Member *member_sign_in(const char *email, const char *passwd)
{
    Member *member = member_find_by_email(email);
    if (member && strcmp(member->passwd, passwd) == 0)
    {
        return member;
    }
    return NULL;
}

Member *member_find_by_id(int member_id)
{
    static Member member;
    if (read_record(MEMBERS_FILE, member_id, &member, sizeof(Member)) == 0)
    {
        return &member;
    }
    return NULL;
}

int member_update(const Member *member)
{
    return update_record(MEMBERS_FILE, member->id, member, sizeof(Member));
}

int member_change_password(Member *member, const char *new_password)
{
    strncpy(member->passwd, new_password, MAX_PASSWD_LEN - 1);
    member->passwd[MAX_PASSWD_LEN - 1] = '\\0';
    return member_update(member);
}

int member_edit_profile(Member *member, const char *new_email, const char *new_phone)
{
    if (new_email)
    {
        strncpy(member->email, new_email, MAX_EMAIL_LEN - 1);
        member->email[MAX_EMAIL_LEN - 1] = '\\0';
    }
    if (new_phone)
    {
        strncpy(member->phone, new_phone, MAX_PHONE_LEN - 1);
        member->phone[MAX_PHONE_LEN - 1] = '\\0';
    }
    return member_update(member);
}

int member_find_all(Member *members, int max_members)
{
    int fd = open(MEMBERS_FILE, O_RDONLY);
    if (fd == -1)
        return 0;
    
    int count = 0;
    Member temp_member;
    while (count < max_members &&
           read(fd, &temp_member, sizeof(Member)) == sizeof(Member))
    {
        members[count] = temp_member;
        // Hide password for security
        strcpy(members[count].passwd, "*****");
        count++;
    }
    close(fd);
    return count;
}

int member_is_paid(int member_id)
{
    Payment *last_payment = payment_find_last_paid(member_id, "fee");
    if (last_payment == NULL)
        return 0;
    time_t now = time(NULL);
    return (last_payment->duedate > now) ? 1 : 0;
}'''

with open('members.c', 'w') as f:
    f.write(members_c_content)

print("Fixed members.c with proper includes")