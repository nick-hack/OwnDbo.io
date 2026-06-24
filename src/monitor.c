#include <stdio.h>

#include "monitor.h"

void show_memory_usage()
{
    printf("Memory Usage : 4 MB\n");
}

void show_cache_usage()
{
    printf("Cache Usage  : 75%%\n");
}

void show_page_usage()
{
    printf("Page Usage   : 32 Pages\n");
}

void show_system_health()
{
    printf("System Health: GOOD\n");
}

void monitor_database()
{
    printf("\n===== DATABASE MONITOR =====\n\n");

    show_memory_usage();

    show_cache_usage();

    show_page_usage();

    show_system_health();

    printf("\n============================\n");
}