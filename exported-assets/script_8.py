# Fix config.c with proper includes
config_c_content = '''#include "config.h"
#include <string.h>

Config cfg;

void config_init(void)
{
    strcpy(cfg.appname, "Library Management");
    cfg.rack_count = 8;
    cfg.max_issue_count = 2;
    cfg.fine_per_day = 5.0;
    cfg.borrow_duration_days = 7;
}'''

with open('config.c', 'w') as f:
    f.write(config_c_content)

print("Fixed config.c with proper includes")