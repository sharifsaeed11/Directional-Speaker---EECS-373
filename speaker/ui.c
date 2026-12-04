#include "ui.h"
#include <stdio.h>

// ==== Global Variables ====
const char * titles[MAX_FILES];  // Audio file titles, in display order
int file_lengths[MAX_FILES];     // Length of each audio file, in seconds
int num_files = 0;               // Total number of audio files
int num_pages = 0;               // Total number of pages
int active_file = -1;   // Index of file currently playing audio. -1 = no file playing.
int displayed_pos = 2;  // Starting Position of Cursor
int displayed_page = 1; // Starting Page
// ==== End Global Variables ====


// ==================== Local Functions ====================

// R: titles and num_files have been set by ui_start_up().
// M: LCD screen.
// E: Clears the screen and draws the first page: the table header on row 0,
//    then up to 3 titles on rows 1-3. Each title is cut or padded to 17
//    characters and followed by its file number at the right edge.
void load_first_page() {

    lcd_command(0x51); // Clear screen

    // ==== Print Table Header ====
        lcd_set_cursor(0, 0);
        lcd_print("TITLE");
        // lcd_set_cursor(0, 19);
        // lcd_print("#");
    // ==== End Table Header ====

    // ==== Print Audio Titles ====
        for (int i = 0; i < 3 && i < num_files; i++) {
            char line[21];

            // snprintf(line, sizeof(line), "%-17.17s %d", titles[i], i + 1);
            snprintf(line, sizeof(line), "%-19.19s", titles[i]);

            lcd_set_cursor(i + 1, 1);
            lcd_print(line);
        }
    // ==== End Print Audio Titles ====
}

// R: displayed_page is a page after the first, and titles and num_files
//    have been set by ui_start_up().
// M: LCD screen.
// E: Clears the screen and draws up to 4 titles for displayed_page, one per
//    row. Each title is cut or padded to 17 characters and followed by its
//    file number at the right edge.
void load_page() {

    int first_index = displayed_page * 4 - 5;
    int num_songs_on_page = num_files - first_index;

    lcd_command(0x51); // Clear screen

    // Print up to 4 titles, each cut or padded to 17 characters.
    for (int i = 0; i < 4 && i < num_songs_on_page; i++) {
        char line[21];

        // Title (17 characters), a space, then the file number at the right edge.
        // snprintf(line, sizeof(line), "%-17.17s %d", titles[first_index + i], first_index + i + 1);
        snprintf(line, sizeof(line), "%-19.19s", titles[first_index + i]); // Removed index from line

        lcd_set_cursor(i, 1);
        lcd_print(line);
    }

}

// R: Nothing.
// M: Global variable: displayed_page, LCD screen.
// E: If not already on the first page, moves up one page and redraws it.
void page_up() {
    if (displayed_page != 1) {
        displayed_page--;
        if (displayed_page == 1) {
            load_first_page();
        } else {
            load_page();
        }
    }
}

// R: Nothing.
// M: Global variable: displayed_page, LCD screen.
// E: If not already on the last page, moves down one page and redraws it.
void page_down() {
    if (displayed_page != num_pages) {
        displayed_page++;
        load_page();
    }
}

// ================== End Local Functions ==================


// ==================== Public Functions ====================
// (See ui.h for their RME headings.)

void load_times(const int times[MAX_FILES]) {
    for (int i = 0; i < num_files; i++) {
        file_lengths[i] = times[i];
    }
}

int ui_start_up(char audio_titles[50][256], const int count) {
// int ui_start_up(char ** audio_titles, const int count) {
    // ==== Start LCD Screen with GUI Config ====
        XMC_UART_CH_Start(CYBSP_DEBUG_UART_HW);

        if (SysTick_Config(SystemCoreClock / TICKS_PER_SECOND) != 0U) {
            CY_ASSERT(0);
            while(1) {}
        }

        delay_ms(150);
        lcd_command(0x41);                  // Display on
        lcd_command_parameter(0x52, 40);    // Contrast: 1–50
        lcd_command_parameter(0x53, 8);     // Brightness: 1–8
        lcd_command(0x51);                  // Clear screen
    // ==== End LCD Screen Start ====

    // ==== Load Audio Titles ====
        if(count == 0) {
            lcd_set_cursor(1, 0);
            lcd_print("NO VALID AUDIO FILES");
            return 1;
        } else {
            num_files = count;
            // Page 1 holds 3 titles (the header takes a row); every later page holds 4.
            num_pages = (count + 4) / 4;
            for(int i = 0; i < count; i++) {
                titles[i] = audio_titles[i];
            }
        }
    // ==== End Load Audio Titles ====

    load_first_page();

    return 0;


}

void ui_scroll(Encoder * encoder) {

    encoder_read(encoder);

    // Only update the screen if the encoder has moved.
    if (encoder->pos != displayed_pos) {

        // Erase the old cursor.
        lcd_set_cursor(displayed_pos - 1, 0);
        lcd_print(" ");

        // Case: Scrolled past the top entry, so go to the previous page.
        if(encoder->pos == 0 && displayed_page != 1) {
            encoder->pos = 4; // Put the cursor on the bottom entry.
            page_up();

        // Case: Scrolled past the bottom entry, so go to the next page.
        } else if(encoder->pos == 5 && displayed_page != num_pages) {
            encoder->pos = 1; // Put the cursor on the top entry.
            page_down();

        // Case: Scrolled above the first entry on page 1, so stay on it.
        } else if(encoder->pos < 2 && displayed_page == 1) {
            encoder->pos = 2; // Stay on first entry.

        // Case: Scrolled below the last entry on the last page, so stay on it.
        } else if(displayed_page == num_pages && encoder->pos > (num_files % 4) + 1) {
            encoder->pos = (num_files % 4) + 1;
        }



        // Draw the new cursor.
        lcd_set_cursor(encoder->pos - 1, 0);
        lcd_print(">");

        displayed_pos = encoder->pos;
    }


}

// Function Written by Claude
int ui_play(Encoder * encoder) {
    #define BAR_CHAR 0xFF   // Full-block character. If it doesn't show a solid block, try '#'.
    #define BAR_COLS 20

    // Remembers where a paused song stopped so playing it again resumes the bar.
    static int paused_file = -1;
    static int paused_step = 0;

    const char * title = titles[active_file];
    int len = strlen(title);

    lcd_command(0x51); // Clear screen

    // ==== Print Title Centered (rows 0-2) ====
        // Split the title into up to 3 lines of at most 20 characters.
        char lines[3][21];
        int num_lines = 0;
        int pos = 0;

        while (pos < len && num_lines < 3) {
            while (title[pos] == ' ') pos++;   // Skip spaces at the start of a line
            int remaining = len - pos;
            if (remaining <= 0) break;

            int take = remaining;
            if (remaining > 20) {
                take = 20;
                for (int i = 20; i > 0; i--) {   // Prefer breaking at a space
                    if (title[pos + i] == ' ') {
                        take = i;
                        break;
                    }
                }
            }

            memcpy(lines[num_lines], title + pos, take);
            lines[num_lines][take] = '\0';
            pos += take;
            num_lines++;
        }

        // 1 line: row 1. 2 lines: rows 0-1. 3 lines: rows 0-2.
        int start_row = (num_lines == 1) ? 1 : 0;
        for (int i = 0; i < num_lines; i++) {
            lcd_set_cursor(start_row + i, (20 - (int)strlen(lines[i])) / 2);
            lcd_print(lines[i]);
        }
    // ==== End Title ====

    // ==== Progress Bar (row 3) ====
        // Resume from where this song was paused, otherwise start at 0.
        int step = (paused_file == active_file) ? paused_step : 0;

        if (step > 0) {                           // Redraw the part already filled
            char bar[BAR_COLS + 1];
            memset(bar, BAR_CHAR, step);
            bar[step] = '\0';
            lcd_set_cursor(3, 0);
            lcd_print(bar);
        }

        int step_ms = file_lengths[active_file] * 1000 / BAR_COLS;  // ms per column
        int was_pressed = switch_read(encoder);   // Ignore the press that started playback
        char block[2] = { (char)BAR_CHAR, '\0' };

        while (step < BAR_COLS) {

            // Wait one step in 10 ms slices so a pause press is noticed quickly.
            for (int waited = 0; waited < step_ms; waited += 10) {
                delay_ms(10);

                // A new press (not a held button) pauses playback.
                int pressed = switch_read(encoder);
                if (pressed && !was_pressed) {
                    // ==== Pause ====
                    paused_file = active_file;
                    paused_step = step;
                    active_file = -1;

                    // TODO: pause the audio here.

                    // Wait (up to ~1 s) for release so ui_select doesn't see the same press.
                    for (int i = 0; i < 100 && switch_read(encoder); i++) {
                        delay_ms(10);
                    }

                    // Return to the list screen the user was on.
                    if (displayed_page == 1) {
                        load_first_page();
                    } else {
                        load_page();
                    }
                    lcd_set_cursor(displayed_pos - 1, 0);
                    lcd_print(">");
                    return 1;
                    // ==== End Pause ====
                }
                was_pressed = pressed;
            }

            // One column's worth of time has passed, so fill the next column.
            step++;
            lcd_set_cursor(3, step - 1);
            lcd_print(block);
        }
    // ==== End Progress Bar ====

    // ==== Song Finished ====
    // Forget any saved pause position and return to the list screen.
    paused_file = -1;
    active_file = -1;

    if (displayed_page == 1) {
        load_first_page();
    } else {
        load_page();
    }
    lcd_set_cursor(displayed_pos - 1, 0);
    lcd_print(">");
    return 0;
    // ==== End Song Finished ====
}


int ui_select(Encoder * encoder) {

    if(switch_read(encoder)) {
        int index = (displayed_page - 1) * 4 + displayed_pos - 2;

        // Case: Selected the active file again, so deselect it (clear the "*").
        if(index == active_file) {

            // Not Used
            // lcd_set_cursor(displayed_pos - 1, 18);
            // lcd_print(" ");

            active_file = -1;
            return index;

        // Case: Selected a different file, so mark it with "*" and make it active.
        } else {

            // lcd_set_cursor(displayed_pos - 1, 18);
            // lcd_print("*");

            active_file = index;

        }

    }

    return active_file;
}


int get_active_file(){
    return active_file;
}

// void ui_ex() {
//     // Sample titles used for testing.
//     const char * gog_soundtrack[] = {
//     "Hooked on a Feeling",
//     "Mr. Blue Sky",
//     "Southern Nights",
//     "My Sweet Lord",
//     "The Chain",
//     "Creep",
//     "Come and Get Your Love",
//     "Ain't No Mountain High Enough",
//     "Spirit in the Sky"

//     };

//     Encoder encoder;
//     encoder_init(&encoder, 3, 8, 3, 7, 3, 9, 5, 0, 2);

//     ui_start_up(gog_soundtrack, 9);

//     // Give every sample song a length of 20 seconds.
//     int song_lengths[MAX_FILES];

//     for (int i = 0; i < 9; i++) {
//         song_lengths[i] = 20;
//     }

//     load_times(song_lengths);

//     // Main loop: scroll while nothing is playing, then select and play.
//     while(1) {
//         if(active_file == -1) {
//             ui_scroll(&encoder);
//         }
//         int select = ui_select(&encoder);
//         if(select != -1) {
//             ui_play(&encoder);
//         }
//     }

//     // ui_start_up(gog_soundtrack, 0);
// }

// ================== End Public Functions ==================