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
    int this_count;
    int text_3;
    unsigned int title_8;
    int local_1;
    int title_9;
    int j;
    unsigned int local_2[16];

    j = 0;
    this_count = 0;
    local_2[0] = 0x31;
    local_2[1] = 0x32;
    local_2[2] = 0x33;
    local_2[3] = 0x34;
    local_2[4] = 0x35;
    local_2[5] = 0x36;
    local_2[6] = 0x37;
    local_2[7] = 0x38;
    local_2[8] = 0x71;
    local_2[9] = 0x77;
    local_2[10] = 0x65;
    local_2[0xb] = 0x72;
    local_2[0xc] = 0x74;
    local_2[0xd] = 0x79;
    local_2[0xe] = 0x75;
    local_2[0xf] = 0x69;
    for (j = 0; j < 10; j = j + 1) {
        (&offer_sponsors)[j] = 0xff;
    }
    for (j = 0; j < 0x1a; j = j + 1) {
        if (sponsor_is_available((int)player_team, j, 1) == 1) {
            *(unsigned int *)(&offer_amounts + this_count * 4) =
                sponsor_offer((int)player_team, j, page_choice_3);
            if (*(int *)(&interest_wanted + sponsors[j].wealth * 4) == 0) {
                local_1 = 4;
            }
            else {
                local_1 = (int)((unsigned int)teams[player_team].sponsor_interest[j] << 4)
                    / *(int *)(&interest_wanted + sponsors[j].wealth * 4);
            }
            if (local_1 < 4) {
                local_1 = 4;
            }
            else if (0x10 < local_1) {
                local_1 = 0x10;
            }
            local_1 >>= 1;
            local_1 <<= 1;
            local_1 = 0x14 - local_1;
            (&offer_races)[this_count] = (unsigned char)local_1;
            *(int *)(&offer_amounts + this_count * 4) = *(int *)(&offer_amounts + this_count * 4) * local_1;
            *(unsigned int *)(&offer_amounts + this_count * 4) = *(unsigned int *)(&offer_amounts + this_count * 4) >> 4;
            if (1000 < *(unsigned int *)(&offer_amounts + this_count * 4)) {
                (&offer_sponsors)[this_count] = (unsigned char)j;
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
        for (j = 0; j < 10; j = j + 1) {
            add_panel_hotspot((&offer_sponsors)[j], 0x12, j * 0x12 + 0x32, panel_width - 0x24, 0x12);
            panel_controls[panel_control_count - 1].key = local_2[j];
        }
        show_panel(0);
    }
}
