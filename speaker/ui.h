#include "lcd_screen.h"
#include "encoder.h"



// Maximum number of audio files the UI can list.
#define MAX_FILES 100

// R: audio_titles holds count titles (each the name of a .wav file),
//    and count <= MAX_FILES.
// M: LCD screen, global variables: titles, num_files, num_pages.
//    The title strings are stored by pointer, not copied, so they must
//    stay valid for as long as the UI is in use.
// E: Starts up the LCD screen (timer, display, contrast, brightness).
//    If there are no audio files (count == 0), prints "NO VALID AUDIO FILES"
//    and returns 1.
//    Otherwise, stores the titles, works out the number of pages,
//    draws the first page (table header plus the first 3 titles),
//    and returns 0.
// int ui_start_up(const char * const audio_titles[], const int count);
int ui_start_up(char audio_titles[50][256], const int count);

// R: encoder has been initialized with a position range of 0 to 5.
// M: encoder (its position may be adjusted), LCD screen,
//    global variables: displayed_pos, displayed_page.
// E: Reads the encoder and, if it moved, moves the ">" cursor to the new entry.
//    Scrolling past the top entry (encoder.pos = 0) goes up a page,
//    unless already on page 1.
//    Scrolling past the bottom entry (encoder.pos = 5) goes down a page,
//    unless already on the last page.
//    The cursor never moves above the first entry or below the last entry.
void ui_scroll(Encoder * encoder);

// R: encoder has been initialized.
// M: LCD screen, global variable: active_file.
// E: If the encoder button is pressed, selects or deselects the entry the
//    cursor is on. A selected entry is marked with a "*" and becomes
//    the active file. Pressing the button on the active file clears the mark
//    and deselects it.
//    Returns the index in the titles array of the file that was selected
//    or deselected, or of the active file if the button was not pressed.
//    Returns -1 if no file is active.
int ui_select(Encoder * encoder);

// R: active_file is a valid index into the titles array (not -1),
//    and load_times() has been called so the file lengths are known.
// M: LCD screen, global variable: active_file, encoder (reads the button).
// E: Shows the active file's title, centered and word-wrapped over
//    up to 3 rows, with a progress bar on the bottom row. The bar fills one
//    column at a time, finishing when the file's length has passed.
//    If the same file was paused earlier, the bar resumes where it stopped.
//    This function blocks until the file finishes or is paused.
//    Pressing the encoder button pauses playback: the progress is remembered,
//    active_file is set to -1, the list screen is redrawn, and 1 is returned.
//    If the file plays to the end, active_file is set to -1,
//    the list screen is redrawn, and 0 is returned.
int ui_play(Encoder * encoder);

// R: times holds at least num_files lengths, in seconds, in the same order
//    as the titles. ui_start_up() has already been called.
// M: Global variable: file_lengths.
// E: Copies the length of each audio file into file_lengths.
void load_times(const int times[MAX_FILES]); // in seconds

// R: Nothing.
// M: Encoder (created locally), LCD screen, all global variables.
// E: An example function for testing the UI library. Loads 9 sample songs
//    (each 20 seconds long) and then loops forever, letting the user
//    scroll, select, and play them. Never returns.
void ui_ex();

int get_active_file();