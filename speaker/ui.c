#include "ui.h"
#include <stdio.h>

// Global Variables
const char * titles[MAX_FILES];
int num_files = 0;
int active_file = -1;
int pages = 0; (num_files > 3) ? (num_files - 3) / 4 : 0;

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
            for(int i = 0; i < count; i++) {
                titles[i] = audio_titles[i];
            }
        }
    // ==== End Load Audio Titles ====

    // ==== Print Table Header ====
        lcd_set_cursor(0, 0);
        lcd_print("TITLE");
        lcd_set_cursor(0, 19);
        lcd_print("#");
    // ==== End Table Header ====

    // ==== Print Audio Titles ====
        // Only the first 3 titles, and the first 18 characters of each title.
        for (int i = 0; i < 3 && i < num_files; i++) {
            char line[21]; // 20 columns + '\0'

            // Title padded/cut to 18, a space, then the number in column 19
            snprintf(line, sizeof(line), "%-18.18s %d", titles[i], i + 1);

            lcd_set_cursor(i + 1, 0);
            lcd_print(line);
        }
    // ==== End Print Audio Titles ====

    return 0;

    
}



void ui_ex() {
    const char * gog_soundtrack[] = {
    "Hooked on a Feeling",
    "Mr. Blue Sky",
    "Southern Nights",
    "My Sweet Lord"
    };

    ui_start_up(gog_soundtrack, 4);

    // ui_start_up(gog_soundtrack, 0);
}