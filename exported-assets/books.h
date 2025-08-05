#ifndef BOOKS_H
#define BOOKS_H

#include "types.h"

Book book_new(int id, const char *name, const char *author, const char *subject,
              double price, const char *isbn);
BookCopy book_copy_new(int id, int bookid, int rack, const char *status);

int book_add_new(const Book *book);
Book *book_find_by_id(int book_id);
int book_find_by_name(const char *name, Book *books, int max_books);
int book_update(const Book *book);

int book_copy_add_new(const BookCopy *copy);
BookCopy *book_copy_find_by_id(int copy_id);
int book_copy_update(const BookCopy *copy);
int book_get_available_copies(int book_id, BookCopy *copies, int max_copies);
int book_copy_change_rack(BookCopy *copy, int new_rack);

#endif // BOOKS_H