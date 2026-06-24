#ifndef STORAGE_H
#define STORAGE_H

void save_config(const char* key, const char* value);

void get_config(const char* key);

void update_config(const char* key, const char* newValue);

void delete_config(const char* key);

#endif