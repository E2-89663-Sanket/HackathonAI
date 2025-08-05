#ifndef PAYMENT_H
#define PAYMENT_H

#include "types.h"

Payment payment_new(int id, int member_id, double amount, const char *type,
                   time_t tx_time, time_t due_date);

int payment_add_new(const Payment *payment);
Payment *payment_find_by_id(int payment_id);
int payment_update(const Payment *payment);
int payment_find_by_member(int member_id, const char *type, Payment *payments, int max_payments);
Payment *payment_find_last_paid(int member_id, const char *type);

#endif // PAYMENT_H