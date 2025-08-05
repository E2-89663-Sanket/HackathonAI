#ifndef CONFIG_H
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

#endif // CONFIG_H