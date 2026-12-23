// MATCH: exact
// Oracle function at virtual address 0x0047b280.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "sponsor.h"
#include "control.h"
#include "team.h"

extern char offer_races;
extern char chosen_offer;
extern unsigned char offer_sponsors;
extern char offer_amounts;
extern int page_choice_3;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern int main_window;
extern int app_instance;
extern int panel_width;
extern int panel_control_count;
extern char interest_wanted;
extern char sponsor_zone_x;
extern char sponsor_zone_y;
extern char sponsor_zone_width;
extern char sponsor_zone_height;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_panel(unsigned char flags);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int find_control(int value);
int disable_control(int control);
int draw_sponsor_offers_panel(void);
int sponsor_offers_panel_action(void);
unsigned int sponsor_is_available(int team, unsigned int sponsor);
unsigned int sponsor_offer(int team, int sponsor, int zone);
int restore_area(int x, int y, int width, int height);

void show_sponsor_offers_panel(void)
{
    int i = 0;
    int text_3;
    unsigned int title_8;
    int local_8;
    int title_9;
    int this_count = 0;
    unsigned int local_1[16] = {
        0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x71, 0x77, 0x65, 0x72, 0x74, 0x79, 0x75, 0x69
    };

    for (i = 0; i < 10; i = i + 1) {
        (&offer_sponsors)[i] = 0xff;
    }
    for (i = 0; i < 0x1a; i = i + 1) {
        if (sponsor_is_available((int)player_team, i, 1) == 1) {
            *(unsigned int *)(&offer_amounts + this_count * 4) =
                sponsor_offer((int)player_team, i, page_choice_3);
            if (*(int *)(&interest_wanted + sponsors[i].wealth * 4) == 0) {
                local_8 = 4;
            }
            else {
                local_8 = (int)((unsigned int)teams[player_team].sponsor_interest[i] << 4)
                    / *(int *)(&interest_wanted + sponsors[i].wealth * 4);
            }
            if (local_8 < 4) {
                local_8 = 4;
            }
            else if (0x10 < local_8) {
                local_8 = 0x10;
            }
            local_8 >>= 1;
            local_8 <<= 1;
            local_8 = 0x14 - local_8;
            (&offer_races)[this_count] = (unsigned char)local_8;
            *(int *)(&offer_amounts + this_count * 4) = *(int *)(&offer_amounts + this_count * 4) * local_8;
            *(unsigned int *)(&offer_amounts + this_count * 4) = *(unsigned int *)(&offer_amounts + this_count * 4) >> 4;
            if (1000 < *(unsigned int *)(&offer_amounts + this_count * 4)) {
                (&offer_sponsors)[this_count] = (unsigned char)i;
                this_count = this_count + 1;
                if (this_count == 10) break;
            }
        }
    }
    if (this_count == 0) {
        LoadStringA(app_instance, 0x1ef1, &title_buffer, 0xff);
        title_8 = (int)&title_buffer;
        LoadStringA(app_instance, 0x1f72, &text_buffer, 0xff);
        text_3 = (int)&text_buffer;
        show_message(main_window, text_3, title_8, 0);
        disable_control(find_control(page_choice_3));
        restore_area(*(unsigned int *)(&sponsor_zone_x + page_choice_3 * 4),
            *(unsigned int *)(&sponsor_zone_y + page_choice_3 * 4),
            *(unsigned int *)(&sponsor_zone_width + page_choice_3 * 4),
            *(unsigned int *)(&sponsor_zone_height + page_choice_3 * 4));
        show_area(*(unsigned int *)(&sponsor_zone_x + page_choice_3 * 4),
            *(unsigned int *)(&sponsor_zone_y + page_choice_3 * 4),
            *(unsigned int *)(&sponsor_zone_width + page_choice_3 * 4),
            *(unsigned int *)(&sponsor_zone_height + page_choice_3 * 4));
    }
    else {
        chosen_offer = 0;
        LoadStringA(app_instance, 0x18a6, &text_buffer, 0xff);
        title_9 = (int)&text_buffer;
        open_panel(title_9, 0x140, 0x180, 4, draw_sponsor_offers_panel, sponsor_offers_panel_action);
        add_panel_buttons(2);
        for (i = 0; i < 10; i = i + 1) {
            add_panel_hotspot((&offer_sponsors)[i], 0x12, i * 0x12 + 0x32, panel_width - 0x24, 0x12);
            panel_controls[panel_control_count - 1].key = local_1[i];
        }
        show_panel(0);
    }
}
