#ifndef REGISTRY_H
#define REGISTRY_H

void reg_set(const char* key, const char* value);

void reg_get(const char* key);

void reg_delete(const char* key);

void reg_list();

#endif