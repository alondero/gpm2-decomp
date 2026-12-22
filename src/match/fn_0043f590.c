// MATCH: exact
// Oracle function at virtual address 0x0043f590.

#include "driver.h"

extern unsigned int page_choice_2;
extern unsigned char panel_text;
extern unsigned int scratch_buffer;
extern unsigned int panel_control;
int show_customise_driver_panel(void);
int next_panel_text_field(int first, int last);
int atoi();

void driver_history_panel_action(void)
{
    struct {
        int loop;
        int value;
    } s;

    s.loop = 0;
    if (panel_control == -1) {
        next_panel_text_field(2, 8);
    }
    else if (panel_control == 0) {
        for (; s.loop < 7; s.loop = s.loop + 1) {
            s.value = atoi(&panel_text + (s.loop + 2) * 5 * 10);
            switch(s.loop) {
            case 0:
                drivers[page_choice_2].races = (unsigned short)s.value;
                *(unsigned short *)(scratch_buffer + 0x20) = (unsigned short)s.value;
                break;
            case 1:
                drivers[page_choice_2].wins = (unsigned short)s.value;
                *(unsigned short *)(scratch_buffer + 0x22) = (unsigned short)s.value;
                break;
            case 2:
                drivers[page_choice_2].points = (unsigned short)s.value;
                *(unsigned short *)(scratch_buffer + 0x24) = (unsigned short)s.value;
                break;
            case 3:
                drivers[page_choice_2].poles = (unsigned short)s.value;
                *(unsigned short *)(scratch_buffer + 0x26) = (unsigned short)s.value;
                break;
            case 4:
                drivers[page_choice_2].fastest_laps = (unsigned short)s.value;
                *(unsigned short *)(scratch_buffer + 0x28) = (unsigned short)s.value;
                break;
            case 5:
                drivers[page_choice_2].points_finishes = (unsigned short)s.value;
                *(unsigned short *)(scratch_buffer + 0x2a) = (unsigned short)s.value;
                break;
            case 6:
                drivers[page_choice_2].championships = (unsigned char)s.value;
                *(unsigned char *)(scratch_buffer + 100) = (unsigned char)s.value;
                break;
            }
        }
        if (((int)(unsigned int)drivers[page_choice_2].races + 0) <
            (int)(unsigned int)drivers[page_choice_2].wins) {
            drivers[page_choice_2].wins =
                drivers[page_choice_2].races;
        }
    }
    if ((panel_control == 0) || (panel_control == 1)) {
        show_customise_driver_panel();
    }
}
