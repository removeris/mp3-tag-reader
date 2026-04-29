#include "file_utils.h"

void strip_newline(char* str) {
    str[strcspn(str, "\r\n")] = '\0';
}

void build_path(char* out, const char* dir, const char* file) {
    size_t len = strlen(dir);

    if (len > 0 && (dir[len - 1] == '\\' || dir[len - 1] == '/')) {
        sprintf(out, "%s%s", dir, file);
    } else {
        sprintf(out, "%s\\%s", dir, file);
    }
}

int is_directory(const char* path) {
    WIN32_FIND_DATAA ffd;
    HANDLE hFind = FindFirstFileA(path, &ffd);

    if (hFind == INVALID_HANDLE_VALUE) {
        return 0;
    }

    FindClose(hFind);

    return (ffd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
}

int list_mp3_files(const char* dir) {
    char searchPath[BUFFER_SIZE];
    WIN32_FIND_DATAA ffd;

    build_path(searchPath, dir, "*.mp3");

    HANDLE hFind = FindFirstFileA(searchPath, &ffd);

    if (hFind == INVALID_HANDLE_VALUE) {
        return PARSE_FAIL;
    }

    printf("MP3 files found:\n");

    do {
        printf("  %s\n", ffd.cFileName);
    } while (FindNextFileA(hFind, &ffd));

    FindClose(hFind);
    return SUCCESS;
}

HANDLE open_mp3_file(const char* dir) {
    char fileName[BUFFER_SIZE];
    char fullPath[BUFFER_SIZE];

    printf("\nEnter file name: ");

    if (!fgets(fileName, BUFFER_SIZE, stdin)) {
        return INVALID_HANDLE_VALUE;
    }

    strip_newline(fileName);
    build_path(fullPath, dir, fileName);

    return CreateFileA(
        fullPath,
        GENERIC_READ | GENERIC_WRITE,
        FILE_SHARE_READ,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );
}