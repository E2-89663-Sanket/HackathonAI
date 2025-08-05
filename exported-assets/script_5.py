# Fix payment.c with proper includes
payment_c_content = '''#include "payment.h"
#include "fileutil.h"
#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

Payment payment_new(int id, int member_id, double amount, const char *type,
                   time_t tx_time, time_t due_date)
{
    Payment payment = {0};
    payment.id = id;
    payment.memberid = member_id;
    payment.amount = amount;
    payment.txtime = tx_time ? tx_time : time(NULL);
    strncpy(payment.type, type ? type : "fee", MAX_TYPE_LEN - 1);
    
    if (strcmp(payment.type, "fee") == 0)
    {
        payment.duedate = due_date ? due_date : (payment.txtime + (28 * 24 * 3600)); // 28 days
    }
    else
    {
        payment.duedate = 0; // No due date for fines
    }
    return payment;
}

int payment_add_new(const Payment *payment)
{
    Payment new_payment = *payment;
    new_payment.id = get_next_id(PAYMENTS_FILE, sizeof(Payment));
    return write_record(PAYMENTS_FILE, &new_payment, sizeof(Payment));
}

Payment *payment_find_by_id(int payment_id)
{
    static Payment payment;
    if (read_record(PAYMENTS_FILE, payment_id, &payment, sizeof(Payment)) == 0)
    {
        return &payment;
    }
    return NULL;
}

int payment_update(const Payment *payment)
{
    return update_record(PAYMENTS_FILE, payment->id, payment, sizeof(Payment));
}

// Helper function for member payment matching
typedef struct
{
    int memberid;
    char type[MAX_TYPE_LEN];
} PaymentCriteria;

static int match_by_member_type(const void *record, const void *criteria)
{
    const Payment *payment = (const Payment *)record;
    const PaymentCriteria *crit = (const PaymentCriteria *)criteria;
    
    if (payment->memberid != crit->memberid)
        return 0;
    if (strcmp(crit->type, "all") == 0)
        return 1;
    return strcmp(payment->type, crit->type) == 0;
}

int payment_find_by_member(int member_id, const char *type, Payment *payments, int max_payments)
{
    PaymentCriteria criteria;
    criteria.memberid = member_id;
    strncpy(criteria.type, type ? type : "fee", MAX_TYPE_LEN - 1);
    
    return find_records(PAYMENTS_FILE, payments, max_payments, sizeof(Payment),
                       match_by_member_type, &criteria);
}

Payment *payment_find_last_paid(int member_id, const char *type)
{
    static Payment payments[100];
    int count = payment_find_by_member(member_id, type, payments, 100);
    
    if (count == 0)
        return NULL;
    
    // Find the most recent payment
    Payment *latest = &payments[0];
    for (int i = 1; i < count; i++)
    {
        if (payments[i].txtime > latest->txtime)
        {
            latest = &payments[i];
        }
    }
    return latest;
}'''

with open('payment.c', 'w') as f:
    f.write(payment_c_content)

print("Fixed payment.c with proper includes")