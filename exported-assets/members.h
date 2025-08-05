#ifndef MEMBERS_H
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

#endif // MEMBERS_H