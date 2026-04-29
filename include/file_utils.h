#ifndef FILE_UTILS_H
#define FILE_UTILS_H

#include <windows.h>
#include <stdio.h>
#include <string.h>

#define PARSE_FAIL -1
#define SUCCESS 0

#define BUFFER_SIZE 260

void strip_newline(char* str);
void build_path(char* out, const char* dir, const char* file);
int is_directory(const char* path);
int list_mp3_files(const char* dir);
HANDLE open_mp3_file(const char* dir);

#endif