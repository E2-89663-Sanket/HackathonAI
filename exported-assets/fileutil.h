#ifndef FILEUTIL_H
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

#endif // FILEUTIL_H