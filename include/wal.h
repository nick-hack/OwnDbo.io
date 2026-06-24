#ifndef WAL_H
#define WAL_H

void wal_write(const char* operation);

void wal_show();

void wal_clear();

#endif