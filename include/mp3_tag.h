#ifndef MP3_TAG_H
#define MP3_TAG_H

#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "file_utils.h"

#define TAG_DATA_SIZE 128
#define MAGIC_SIZE 3
#define TITLE_SIZE 30
#define ARTIST_SIZE 30
#define ALBUM_SIZE 30
#define YEAR_SIZE 4
#define COMMENT_SIZE 30

typedef struct {
    char magic[MAGIC_SIZE + 1];
    char title[TITLE_SIZE + 1];
    char artist[ARTIST_SIZE + 1];
    char album[ALBUM_SIZE + 1];
    char year[YEAR_SIZE + 1];
    char comment[COMMENT_SIZE + 1];
    unsigned char genre;
} mp3Tag_t;

int read_tag(HANDLE hFile, mp3Tag_t* tag);
int write_tag(HANDLE hFile, const mp3Tag_t* tag);
void input_tag(mp3Tag_t* tag);
void output_tag(const mp3Tag_t* tag);

#endif