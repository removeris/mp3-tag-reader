#include "mp3_tag.h"
#include "file_utils.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <memory>

struct VirtualFreeDeleter {
    void operator()(char* ptr) const {
        if (ptr) {
            VirtualFree(ptr, 0, MEM_RELEASE);
        }
    }
};

typedef std::unique_ptr<char, VirtualFreeDeleter> VirtualBuffer;

static void copy_field(char* dest, int destSize, const char* src) {
    memset(dest, 0, destSize);
    strncpy(dest, src, destSize - 1);
}

int read_tag(HANDLE hFile, mp3Tag_t* tag) {
    DWORD fileSize = GetFileSize(hFile, NULL);

    if (fileSize == INVALID_FILE_SIZE || fileSize < TAG_DATA_SIZE) {
        return PARSE_FAIL;
    }

    VirtualBuffer buffer((char*)VirtualAlloc(
        NULL,
        TAG_DATA_SIZE,
        MEM_COMMIT | MEM_RESERVE,
        PAGE_READWRITE
    ));

    if (!buffer) {
        return PARSE_FAIL;
    }

    SetFilePointer(hFile, -TAG_DATA_SIZE, NULL, FILE_END);

    DWORD bytesRead = 0;

    if (!ReadFile(hFile, buffer.get(), TAG_DATA_SIZE, &bytesRead, NULL) ||
        bytesRead != TAG_DATA_SIZE) {
        return PARSE_FAIL;
    }

    if (strncmp(buffer.get(), "TAG", MAGIC_SIZE) != 0) {
        return PARSE_FAIL;
    }

    int idx = 0;

    strncpy(tag->magic, &buffer.get()[idx], MAGIC_SIZE);
    tag->magic[MAGIC_SIZE] = '\0';
    idx += MAGIC_SIZE;

    strncpy(tag->title, &buffer.get()[idx], TITLE_SIZE);
    tag->title[TITLE_SIZE] = '\0';
    idx += TITLE_SIZE;

    strncpy(tag->artist, &buffer.get()[idx], ARTIST_SIZE);
    tag->artist[ARTIST_SIZE] = '\0';
    idx += ARTIST_SIZE;

    strncpy(tag->album, &buffer.get()[idx], ALBUM_SIZE);
    tag->album[ALBUM_SIZE] = '\0';
    idx += ALBUM_SIZE;

    strncpy(tag->year, &buffer.get()[idx], YEAR_SIZE);
    tag->year[YEAR_SIZE] = '\0';
    idx += YEAR_SIZE;

    strncpy(tag->comment, &buffer.get()[idx], COMMENT_SIZE);
    tag->comment[COMMENT_SIZE] = '\0';
    idx += COMMENT_SIZE;

    tag->genre = (unsigned char)buffer.get()[idx];

    return SUCCESS;
}

int write_tag(HANDLE hFile, const mp3Tag_t* tag) {
    DWORD fileSize = GetFileSize(hFile, NULL);

    if (fileSize == INVALID_FILE_SIZE) {
        return PARSE_FAIL;
    }

    VirtualBuffer buffer((char*)VirtualAlloc(
        NULL,
        TAG_DATA_SIZE,
        MEM_COMMIT | MEM_RESERVE,
        PAGE_READWRITE
    ));

    if (!buffer) {
        return PARSE_FAIL;
    }

    memset(buffer.get(), 0, TAG_DATA_SIZE);

    int idx = 0;

    memcpy(&buffer.get()[idx], "TAG", MAGIC_SIZE);
    idx += MAGIC_SIZE;

    memcpy(&buffer.get()[idx], tag->title, TITLE_SIZE);
    idx += TITLE_SIZE;

    memcpy(&buffer.get()[idx], tag->artist, ARTIST_SIZE);
    idx += ARTIST_SIZE;

    memcpy(&buffer.get()[idx], tag->album, ALBUM_SIZE);
    idx += ALBUM_SIZE;

    memcpy(&buffer.get()[idx], tag->year, YEAR_SIZE);
    idx += YEAR_SIZE;

    memcpy(&buffer.get()[idx], tag->comment, COMMENT_SIZE);
    idx += COMMENT_SIZE;

    buffer.get()[idx] = tag->genre;

    mp3Tag_t oldTag = {};

    if (read_tag(hFile, &oldTag) == SUCCESS) {
        SetFilePointer(hFile, -TAG_DATA_SIZE, NULL, FILE_END);
    } else {
        SetFilePointer(hFile, 0, NULL, FILE_END);
    }

    DWORD bytesWritten = 0;

    if (!WriteFile(hFile, buffer.get(), TAG_DATA_SIZE, &bytesWritten, NULL) ||
        bytesWritten != TAG_DATA_SIZE) {
        return PARSE_FAIL;
    }

    return SUCCESS;
}

void input_tag(mp3Tag_t* tag) {
    char temp[BUFFER_SIZE];

    strcpy(tag->magic, "TAG");

    printf("Title: ");
    fgets(temp, BUFFER_SIZE, stdin);
    strip_newline(temp);
    copy_field(tag->title, TITLE_SIZE + 1, temp);

    printf("Artist: ");
    fgets(temp, BUFFER_SIZE, stdin);
    strip_newline(temp);
    copy_field(tag->artist, ARTIST_SIZE + 1, temp);

    printf("Album: ");
    fgets(temp, BUFFER_SIZE, stdin);
    strip_newline(temp);
    copy_field(tag->album, ALBUM_SIZE + 1, temp);

    printf("Year: ");
    fgets(temp, BUFFER_SIZE, stdin);
    strip_newline(temp);
    copy_field(tag->year, YEAR_SIZE + 1, temp);

    printf("Comment: ");
    fgets(temp, BUFFER_SIZE, stdin);
    strip_newline(temp);
    copy_field(tag->comment, COMMENT_SIZE + 1, temp);

    printf("Genre number 0-255: ");
    fgets(temp, BUFFER_SIZE, stdin);
    strip_newline(temp);
    tag->genre = (unsigned char)atoi(temp);
}

void output_tag(const mp3Tag_t* tag) {
    printf("Artist:  %s\n", tag->artist);
    printf("Title:   %s\n", tag->title);
    printf("Album:   %s\n", tag->album);
    printf("Year:    %s\n", tag->year);
    printf("Comment: %s\n", tag->comment);
    printf("Genre:   %u\n", tag->genre);
}