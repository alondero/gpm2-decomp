// MATCH: exact
// Oracle function at virtual address 0x0047b800.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
#undef sprintf
#include "staff.h"

extern unsigned char offer_races;
extern unsigned char chosen_offer;
extern unsigned char offer_sponsors;
extern unsigned char DAT_0067dc2e;
extern char offer_amounts;
extern int page_choice_3;
extern char unsaved_changes;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char title_buffer;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern char sponsor_zone_x;
extern char sponsor_zone_y;
extern char sponsor_zone_width;
extern char sponsor_zone_height;
void close_panel(int flags);
void refresh_panel();
int find_commercial_manager(int team);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int find_control(int value);
void disable_control(int control);
void redraw_chosen_zone();
void sign_sponsor(int sponsor, int team, int slot, int amount, unsigned int races);
void draw_sponsor_offers_panel(void);
void restore_area(int x, int y, int width, int height);
char *money_text(int amount);
int rand();
int sprintf();

void sponsor_offers_panel_action(void)
{
    char buf_2[300];
    char *the_fmt0;
    char *the_msg;
    int manager_2;
    char *this_arg0;
    char *this_fmt1;

    switch (panel_control) {
    case 0:
        LoadStringA(app_instance, 0x1f73, &text_buffer, 0xff);
        the_fmt0 = &text_buffer;
        sprintf(buf_2, the_fmt0,
            money_text(*(unsigned int *)(&offer_amounts + (unsigned int)chosen_offer * 4)),
            (&offer_races)[chosen_offer]);
        LoadStringA(app_instance, 0x1ef1, &text_buffer, 0xff);
        this_arg0 = &text_buffer;
        if (show_message(main_window, buf_2, this_arg0, 4) == 6) {
            close_panel(0);
            disable_control(find_control(page_choice_3 + 0x14));
            sign_sponsor((&offer_sponsors)[chosen_offer], (int)player_team, page_choice_3,
                *(unsigned int *)(&offer_amounts + (unsigned int)chosen_offer * 4),
                (&offer_races)[chosen_offer]);
            unsaved_changes = 1;
            restore_area(*(unsigned int *)(&sponsor_zone_x + page_choice_3 * 4),
                *(unsigned int *)(&sponsor_zone_y + page_choice_3 * 4),
                *(unsigned int *)(&sponsor_zone_width + page_choice_3 * 4),
                *(unsigned int *)(&sponsor_zone_height + page_choice_3 * 4));
            redraw_chosen_zone();
        }
        else {
            if (((rand() * 2) / 0x7fff == 0) &&
                (0 < commercial_managers[find_commercial_manager((int)player_team)].morale)) {
                manager_2 = find_commercial_manager((int)player_team);
                (commercial_managers[manager_2].morale)--;
            }
            LoadStringA(app_instance, 0x1ef1, &title_buffer, 0xff);
            the_msg = &title_buffer;
            LoadStringA(app_instance, 0x1ef4, &text_buffer, 0xff);
            this_fmt1 = &text_buffer;
            show_message(main_window, this_fmt1, the_msg, 0);
        }
        break;
    case 1:
        close_panel(0);
        break;
    default:
        if ((&DAT_0067dc2e)[panel_control] != 0xff) {
            chosen_offer = panel_control - 2;
            draw_sponsor_offers_panel();
            refresh_panel();
        }
        break;
    }
}
