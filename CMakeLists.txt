cmake_minimum_required(VERSION 3.20)

project(AniketOSDB C)

set(CMAKE_C_STANDARD 11)

include_directories(include)

add_executable(AniketOSDB
    src/main.c
    src/storage.c
    src/registry.c
    src/userdb.c
    src/package.c
    src/cache.c
    src/wal.c
    src/recovery.c
)