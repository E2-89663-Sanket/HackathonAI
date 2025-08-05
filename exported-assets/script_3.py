# Fix books.c with proper includes
books_c_content = '''#include "books.h"
#include "fileutil.h"
#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

Book book_new(int id, const char *name, const char *author, const char *subject,
              double price, const char *isbn)
{
    Book book = {0};
    book.id = id;
    book.price = price;
    strncpy(book.name, name ? name : "", MAX_NAME_LEN - 1);
    strncpy(book.author, author ? author : "", MAX_NAME_LEN - 1);
    strncpy(book.subject, subject ? subject : "", MAX_SUBJECT_LEN - 1);
    strncpy(book.isbn, isbn ? isbn : "", MAX_ISBN_LEN - 1);
    return book;
}

BookCopy book_copy_new(int id, int bookid, int rack, const char *status)
{
    BookCopy copy = {0};
    copy.id = id;
    copy.bookid = bookid;
    copy.rack = rack;
    strncpy(copy.status, status ? status : "available", MAX_STATUS_LEN - 1);
    return copy;
}

int book_add_new(const Book *book)
{
    Book new_book = *book;
    new_book.id = get_next_id(BOOKS_FILE, sizeof(Book));
    return write_record(BOOKS_FILE, &new_book, sizeof(Book));
}

Book *book_find_by_id(int book_id)
{
    static Book book;
    if (read_record(BOOKS_FILE, book_id, &book, sizeof(Book)) == 0)
    {
        return &book;
    }
    return NULL;
}

// Helper function for name matching
static int match_by_name(const void *record, const void *criteria)
{
    const Book *book = (const Book *)record;
    const char *name = (const char *)criteria;
    return strstr(book->name, name) != NULL;
}

int book_find_by_name(const char *name, Book *books, int max_books)
{
    return find_records(BOOKS_FILE, books, max_books, sizeof(Book),
                       match_by_name, name);
}

int book_update(const Book *book)
{
    return update_record(BOOKS_FILE, book->id, book, sizeof(Book));
}

int book_copy_add_new(const BookCopy *copy)
{
    BookCopy new_copy = *copy;
    new_copy.id = get_next_id(COPIES_FILE, sizeof(BookCopy));
    return write_record(COPIES_FILE, &new_copy, sizeof(BookCopy));
}

BookCopy *book_copy_find_by_id(int copy_id)
{
    static BookCopy copy;
    if (read_record(COPIES_FILE, copy_id, &copy, sizeof(BookCopy)) == 0)
    {
        return &copy;
    }
    return NULL;
}

int book_copy_update(const BookCopy *copy)
{
    return update_record(COPIES_FILE, copy->id, copy, sizeof(BookCopy));
}

// Helper function for available copies matching
static int match_available_by_bookid(const void *record, const void *criteria)
{
    const BookCopy *copy = (const BookCopy *)record;
    int bookid = *(const int *)criteria;
    return (copy->bookid == bookid && strcmp(copy->status, "available") == 0);
}

int book_get_available_copies(int book_id, BookCopy *copies, int max_copies)
{
    return find_records(COPIES_FILE, copies, max_copies, sizeof(BookCopy),
                       match_available_by_bookid, &book_id);
}

int book_copy_change_rack(BookCopy *copy, int new_rack)
{
    copy->rack = new_rack;
    return book_copy_update(copy);
}'''

with open('books.c', 'w') as f:
    f.write(books_c_content)

print("Fixed books.c with proper includes")