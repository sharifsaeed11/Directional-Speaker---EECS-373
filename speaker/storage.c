// Created with ChatGPT by Andrew (11/29)

#include "ff.h"
#include <string.h>

#define MAX_FILES 20
#define MAX_FILENAME_LENGTH 50

// Stores the filenames found on the SD card
char wav_files[MAX_FILES][MAX_FILENAME_LENGTH];
int wav_file_count = 0;

// Checks whether a filename ends in .wav
static int is_wav_file(const char *filename) {
    const char *ext = strrchr(filename, '.');

    if (ext == NULL) {
        return 0;
    }

    return (strcmp(ext, ".wav") == 0 ||
            strcmp(ext, ".WAV") == 0);
}

void scan_wav_files(void) {
    DIR dir;
    FILINFO fno;
    FRESULT res;

    wav_file_count = 0;

    // Open the Music directory on the SD card
    res = f_opendir(&dir, "0:/Music");

    if (res != FR_OK) {
        return;
    }

    // Read directory entries one at a time
    while (wav_file_count < MAX_FILES) {

        res = f_readdir(&dir, &fno);

        if (res != FR_OK || fno.fname[0] == '\0') {
            break;
        }

        // Skip folders and non-WAV files
        if (!(fno.fattrib & AM_DIR) &&
            is_wav_file(fno.fname)) {

            strncpy(
                wav_files[wav_file_count],
                fno.fname,
                MAX_FILENAME_LENGTH - 1
            );

            wav_files[wav_file_count][MAX_FILENAME_LENGTH - 1] = '\0';

            wav_file_count++;
        }
    }

    // Close the directory
    f_closedir(&dir);
}