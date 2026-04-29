#include "mp3_tag.h"

int main(int argc, char** argv) {
    char dir[BUFFER_SIZE];

    if (argc > 1) {
        strncpy(dir, argv[1], BUFFER_SIZE - 1);
        dir[BUFFER_SIZE - 1] = '\0';
    } else {
        strcpy(dir, ".");
    }

    if (!is_directory(dir)) {
        printf("Directory not found.\n");
        printf("Usage: %s <directory>\n", argv[0]);
        return -1;
    }

    if (list_mp3_files(dir) == PARSE_FAIL) {
        printf("No .mp3 files found.\n");
        return -1;
    }

    HANDLE hFile = open_mp3_file(dir);

    if (hFile == INVALID_HANDLE_VALUE) {
        printf("Could not open file.\n");
        return -1;
    }

    mp3Tag_t tag = {};

    if (read_tag(hFile, &tag) == SUCCESS) {
        printf("\nCurrent ID3v1 tag:\n");
        output_tag(&tag);
    } else {
        printf("\nNo valid ID3v1 tag found. A new one will be written.\n");
    }

    printf("\nEnter new tag data:\n");
    input_tag(&tag);

    if (write_tag(hFile, &tag) == PARSE_FAIL) {
        printf("Failed to write tag.\n");
        CloseHandle(hFile);
        return -1;
    }

    printf("\nUpdated tag:\n");
    output_tag(&tag);

    CloseHandle(hFile);
    return 0;
}