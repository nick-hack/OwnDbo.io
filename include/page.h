#ifndef PAGE_H
#define PAGE_H

#define PAGE_SIZE 4096

void allocate_page();

void write_page(int pageNumber, const char* data);

void read_page(int pageNumber);

void free_page(int pageNumber);

#endif