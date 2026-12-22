// MATCH: exact
// Oracle function at virtual address 0x00479430.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "sponsor.h"
#include "team.h"

extern unsigned char DAT_0067dc20;
extern unsigned char DAT_0067dc21;
extern unsigned char DAT_0067dc22;
extern unsigned char DAT_0067dc23;
extern unsigned char DAT_0067dc24;
extern unsigned int page_choice_2;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char title_buffer;
extern unsigned int main_window;
extern int app_instance;
extern unsigned int pressed_key;
extern unsigned char sponsor_zone_x;
extern unsigned char sponsor_zone_y;
extern unsigned char sponsor_zone_width;
extern unsigned char sponsor_zone_height;
extern unsigned char zone_class;
extern unsigned char DAT_007184a8;
extern unsigned char DAT_007184ac;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int open_page(int draw, int handler, int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(int flags);
int add_icon_bar();
int sponsor_zones_page_key(void);
int draw_sponsor_zones_page(void);
int sponsor_zones_page_action(void);
unsigned int sponsor_is_available(int team, unsigned int sponsor);
int show_advice_panel(int advice);

void show_sponsor_zones_page(int param_1)
{
    char *this_slot3;
    char *the_title;
    char *this_slot2;
    char *title_3;
    char *this_slot1;
    char *title_2;
    char *this_slot0;
    char *title_a;
    int the_money_left;
    unsigned int a;
    int local_y;
    int this_count;
    int local_x;
    unsigned int budget_9;

    a = 0;
    this_count = 0;
    if (param_1 == 0) {
        LoadStringA(app_instance, 0x18bb, &title_buffer, 0xff);
        title_a = &title_buffer;
        LoadStringA(app_instance, 0x3b15, &text_buffer, 0xff);
        this_slot0 = &text_buffer;
        show_message(main_window, this_slot0, title_a, 0);
    }
    else {
        DAT_0067dc24 = 0;
        DAT_0067dc23 = DAT_0067dc24;
        DAT_0067dc22 = DAT_0067dc23;
        DAT_0067dc21 = DAT_0067dc22;
        DAT_0067dc20 = DAT_0067dc21;
        for (; (int)a < 0x1a; a = a + 1) {
            if (sponsor_is_available((int)player_team, a, 0x10) == 1) {
                the_money_left = sponsors[a].money_left;
                budget_9 = sponsors[a].budget;
                if (budget_9 <= (unsigned int)(the_money_left * 2)) {
                    DAT_0067dc20 = 1;
                    a = 0x1a;
                }
                if (budget_9 <= (unsigned int)(the_money_left * 5)) {
                    DAT_0067dc21 = 1;
                }
                if (budget_9 <= (unsigned int)(the_money_left * 100) / 0xf) {
                    DAT_0067dc22 = 1;
                }
                if (budget_9 <= (unsigned int)(the_money_left * 10)) {
                    DAT_0067dc23 = 1;
                }
                if (budget_9 <= (unsigned int)(the_money_left * 0x14)) {
                    DAT_0067dc24 = 1;
                }
            }
        }
        page_choice_2 = 0;
        open_page((void *)draw_sponsor_zones_page, (void *)sponsor_zones_page_action, (void *)sponsor_zones_page_key);
        add_control(99, &DAT_007184a8, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
        for (a = 0; a < 0x16; a = a + 1) {
            if (((&DAT_0067dc20)[*(int *)(&zone_class + a * 4)] == 1) &&
                (teams[player_team].sponsor[a] == 0xff)) {
                local_x = (*(int *)(&sponsor_zone_width + a * 4) >> 1) +
                    *(int *)(&sponsor_zone_x + a * 4) - 10;
                local_y = (*(int *)(&sponsor_zone_height + a * 4) >> 1) +
                    *(int *)(&sponsor_zone_y + a * 4) - 10;
                add_control(a + 0x14, &DAT_007184ac, local_x, local_y, 1, 0, 0, a * 2 + 0x5d, 0x8000);
                this_count = this_count + 1;
            }
        }
        add_icon_bar();
        show_page(0);
        if (DAT_0067dc24 == 0) {
            LoadStringA(app_instance, 0x1ef1, &title_buffer, 0xff);
            title_2 = &title_buffer;
            LoadStringA(app_instance, 0x1fa9, &text_buffer, 0xff);
            this_slot1 = &text_buffer;
            show_message(main_window, this_slot1, title_2, 0);
        }
        else if (this_count == 0) {
            LoadStringA(app_instance, 0x1ef1, &title_buffer, 0xff);
            title_3 = &title_buffer;
            LoadStringA(app_instance, 0x2390, &text_buffer, 0xff);
            this_slot2 = &text_buffer;
            show_message(main_window, this_slot2, title_3, 0);
        }
        else {
            LoadStringA(app_instance, 0x1ef1, &title_buffer, 0xff);
            the_title = &title_buffer;
            LoadStringA(app_instance, 0x1faa, &text_buffer, 0xff);
            this_slot3 = &text_buffer;
            show_message(main_window, this_slot3, the_title, 0);
        }
        show_advice_panel(0x22);
        pressed_key = 0;
    }
}
