#ifndef LOCK_H
#define LOCK_H

void acquire_shared_lock();

void acquire_exclusive_lock();

void release_lock();

void show_lock_status();

#endif