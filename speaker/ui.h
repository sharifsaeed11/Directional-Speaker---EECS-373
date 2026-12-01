#include "lcd_screen.h"
#include "encoder.h"

#define MAX_FILES 100

// Global Variables (May not need in header file)
// extern const char * titles[MAX_FILES];
// extern int num_files;
// extern int active_file;

// R: An array of audio titles and the number of audio files (count).
// M: Global Variables: titles and num_files
// E: Returns 1 if there are no audio files in the array (count == 0),
//    prints a message saying "No Valid Audio Files".
//    Else, returns 0 and prints the first 3 songs along with the table header.
//    Assumes all titles are from .wav files.
int ui_start_up(const char * const audio_titles[], const int count);

// R: Encoder (MIN = 0, MAX = 5)
// M: Encoder, Global Variable: displayed_pos
// E: Scrolls to the next set of entries.
//    If encoder.pos = 0 && page != 1, go up a page.
//    If encoder pos = 5 != last page, do down a page.
void ui_scroll(Encoder * encoder);

// R: 
int select_audio_file(const Encoder * encoder);

// E: An example function used for testing the functionality of the UI library.
void ui_ex();