#include "ui.h"
#include <stdio.h>

// Global Variables
const char * titles[MAX_FILES];
int file_lengths[MAX_FILES]; // in seconds
int num_files = 0;
int num_pages = 0;
int active_file = -1;   // Index of file currently playing audio. -1 = no file playing.
int displayed_pos = 2;  // Starting Position of Cursor
int displayed_page = 1; // Starting Page

void load_times(const int times[MAX_FILES]) {
    for (int i = 0; i < num_files; i++) {
        file_lengths[i] = times[i];
    }
}

void load_first_page() {

    lcd_command(0x51); // Clear screen

    // ==== Print Table Header ====
        lcd_set_cursor(0, 0);
        lcd_print("TITLE");
        lcd_set_cursor(0, 19);
        lcd_print("#");
    // ==== End Table Header ====

    // ==== Print Audio Titles ====
        for (int i = 0; i < 3 && i < num_files; i++) {
            char line[21];

            snprintf(line, sizeof(line), "%-17.17s %d", titles[i], i + 1);

            lcd_set_cursor(i + 1, 1);
            lcd_print(line);
        }
    // ==== End Print Audio Titles ====
}

void load_page() {

    int first_index = displayed_page * 4 - 5;
    int num_songs_on_page = num_files - first_index;

    lcd_command(0x51); // Clear screen

    // Only the first 18 characters of each title.
    for (int i = 0; i < 4 && i < num_songs_on_page; i++) {
        char line[21];

        // Title padded/cut to 18, a space, then the number in column 19
        snprintf(line, sizeof(line), "%-17.17s %d", titles[first_index + i], first_index + i + 1);

        lcd_set_cursor(i, 1);
        lcd_print(line);
    }

}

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

void page_down() {
    if (displayed_page != num_pages) {
        displayed_page++;
        load_page();
    }
}

int ui_start_up(const char * const audio_titles[], const int count) {
    // ==== Start LCD Screen with GUI Config ====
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

    if (encoder->pos != displayed_pos) {

        lcd_set_cursor(displayed_pos - 1, 0);
        lcd_print(" ");
        
        // Case: Scroll Up (Next Page)
        if(encoder->pos == 0 && displayed_page != 1) {
            encoder->pos = 4; // Set encoder.pos to bottom entry.
            page_up();
        
        // Case: Scroll Down (Next Page)
        } else if(encoder->pos == 5 && displayed_page != num_pages) {
            encoder->pos = 1; // Set encoder.pos to top entry.
            page_down();
        
        // Case: Scroll Up on First Page
        } else if(encoder->pos < 2 && displayed_page == 1) {
            encoder->pos = 2; // Stay on first entry.

        // Case: Scroll Down on Last Page
        } else if(displayed_page == num_pages && encoder->pos > (num_files % 4) + 1) {
            encoder->pos = (num_files % 4) + 1;
        }

        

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
        char lines[3][21];
        int num_lines = 0;
        int pos = 0;

        while (pos < len && num_lines < 3) {
            while (title[pos] == ' ') pos++;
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
                }
                was_pressed = pressed;
            }

            step++;
            lcd_set_cursor(3, step - 1);
            lcd_print(block);
        }
    // ==== End Progress Bar ====

    // ==== Song Finished ====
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
}


int ui_select(Encoder * encoder) {

    if(switch_read(encoder)) {
        int index = displayed_page == 1 ? 0 : (displayed_page - 1) * 4 + (displayed_pos - 1);
        if(index == active_file) {

            lcd_set_cursor(displayed_pos - 1, 18);
            lcd_print(" ");

            active_file = -1;
            return index;
            
        } else {

            lcd_set_cursor(displayed_pos - 1, 18);
            lcd_print("*");

            active_file = index;

        }

    }

    return active_file;
}

void ui_ex() {
    const char * gog_soundtrack[] = {
    "Hooked on a Feeling",
    "Mr. Blue Sky",
    "Southern Nights",
    "My Sweet Lord",
    "The Chain",
    "Creep",
    "Come and Get Your Love",
    "Ain't No Mountain High Enough",
    "Spirit in the Sky"

    };

    Encoder encoder;
    encoder_init(&encoder, 3, 8, 3, 7, 3, 9, 5, 0, 2);

    ui_start_up(gog_soundtrack, 9);

    int song_lengths[MAX_FILES];

    for (int i = 0; i < 9; i++) {
        song_lengths[i] = 20;
    }

    load_times(song_lengths);

    while(1) { 
        if(active_file == -1) {
            ui_scroll(&encoder);
        }
        int select = ui_select(&encoder);
        if(select != -1) {
            ui_play(&encoder);
        }
    }

    // ui_start_up(gog_soundtrack, 0);
}