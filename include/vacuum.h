#ifndef VACUUM_H
#define VACUUM_H

void start_vacuum();

void compact_database();

void reclaim_free_pages();

void stop_vacuum();

void show_vacuum_status();

#endif