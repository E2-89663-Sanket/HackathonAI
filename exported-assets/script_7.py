# Fix fileutil.c with proper includes
fileutil_c_content = '''#include "fileutil.h"
#include "types.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>

int file_exists(const char *filename)
{
    struct stat st;
    return (stat(filename, &st) == 0);
}

int create_file_if_not_exists(const char *filename)
{
    if (!file_exists(filename))
    {
        int fd = open(filename, O_CREAT | O_WRONLY, 0644);
        if (fd == -1)
            return -1;
        close(fd);
    }
    return 0;
}

int get_file_record_count(const char *filename, size_t record_size)
{
    struct stat st;
    if (stat(filename, &st) != 0)
        return 0;
    return st.st_size / record_size;
}

int get_next_id(const char *filename, size_t record_size)
{
    return get_file_record_count(filename, record_size) + 1;
}

int read_record(const char *filename, int id, void *record, size_t record_size)
{
    int fd = open(filename, O_RDONLY);
    if (fd == -1)
        return -1;
    
    off_t offset = (id - 1) * record_size;
    if (lseek(fd, offset, SEEK_SET) == -1)
    {
        close(fd);
        return -1;
    }
    
    ssize_t bytes_read = read(fd, record, record_size);
    close(fd);
    return (bytes_read == (ssize_t)record_size) ? 0 : -1;
}

int write_record(const char *filename, const void *record, size_t record_size)
{
    create_file_if_not_exists(filename);
    int fd = open(filename, O_WRONLY | O_APPEND);
    if (fd == -1)
        return -1;
    
    ssize_t bytes_written = write(fd, record, record_size);
    close(fd);
    return (bytes_written == (ssize_t)record_size) ? 0 : -1;
}

int update_record(const char *filename, int id, const void *record, size_t record_size)
{
    int fd = open(filename, O_WRONLY);
    if (fd == -1)
        return -1;
    
    off_t offset = (id - 1) * record_size;
    if (lseek(fd, offset, SEEK_SET) == -1)
    {
        close(fd);
        return -1;
    }
    
    ssize_t bytes_written = write(fd, record, record_size);
    close(fd);
    return (bytes_written == (ssize_t)record_size) ? 0 : -1;
}

int find_records(const char *filename, void *records, int max_records,
                size_t record_size, int (*match_func)(const void *record, const void *criteria),
                const void *criteria)
{
    int fd = open(filename, O_RDONLY);
    if (fd == -1)
        return 0;
    
    int count = 0;
    void *temp_record = malloc(record_size);
    if (!temp_record)
    {
        close(fd);
        return -1;
    }
    
    while (count < max_records && read(fd, temp_record, record_size) == (ssize_t)record_size)
    {
        if (match_func(temp_record, criteria))
        {
            memcpy((char *)records + (count * record_size), temp_record, record_size);
            count++;
        }
    }
    
    free(temp_record);
    close(fd);
    return count;
}

void clear_screen(void)
{
    printf("\\033[2J\\033[H");
}

void wait_for_input(void)
{
    printf("Press Enter to continue...");
    while (getchar() != '\\n');
}'''

with open('fileutil.c', 'w') as f:
    f.write(fileutil_c_content)

print("Fixed fileutil.c with proper includes")