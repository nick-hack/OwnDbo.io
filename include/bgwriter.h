#ifndef BGWRITER_H
#define BGWRITER_H

void start_background_writer();

void flush_dirty_pages();

void stop_background_writer();

void show_bgwriter_status();

#endif