#include "lcd_screen.h"
#include "encoder.h"

#define MAX_FILES 100

// Global Variables
extern const char * titles[MAX_FILES];
extern int num_files;
extern int active_file; // Index of file currently playing audio.

// R: An array of audio titles and the number of audio files (count).
// M: Global Variables: titles and num_files
// E: Returns 1 if there are no audio files in the array (count == 0),
//    prints a message saying "No Valid Audio Files".
//    Else, returns 0 and prints the first 3 songs along with the table header.
//    Assumes all titles are from .wav files.
int ui_start_up(const char * const audio_titles[], const int count);

// R: Encoder (MIN = 0, MAX = 3), number of audio files (count)
// E: Returns 1 if you cannot scroll any further, and prints a message.
//    Else, returns 0 and scrolls to the next set of entries.
int ui_scroll(const Encoder * encoder, const int count);

// R: 
int select_audio_file(const Encoder * encoder);

// E: An example function used for testing the functionality of the UI library.
void ui_ex();