// MATCH: exact
// Oracle function at virtual address 0x00464750.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern int page_choice_1;
extern int page_choice_3;
extern char team_names;
extern int asking_price;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern unsigned char *component_names;
int close_panel(unsigned char flags);
int refresh_panel(void);
int draw_team_bar(int redraw);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_acquire_part_panel(void);
int stop_making_part(int team, int component);
unsigned int copy_better_parts(int team, int other_team, int component);
int send_acquired_part(int team, int other_team, int component, unsigned char is_bought);
int book_payment(unsigned int team, int item, int amount);
int open_acquire_technology_page(void);
unsigned char * newest_part(int team, int component);
int sprintf();

void buy_designs_panel_action(void)
{
    char the_text[200];
    int the_head;
    int this_tail;

    if (panel_control == 1) {
        close_panel(0);
        if (book_payment((int)player_team, 0x16, asking_price) != 3) {
            copy_better_parts(page_choice_1, (int)player_team, page_choice_3);
            send_acquired_part(page_choice_1, (int)player_team, page_choice_3, 1);
            draw_team_bar(1);
            LoadStringA(app_instance, 0x1f3c, &text_buffer, 0xff);
            the_head = (int)&text_buffer;
            sprintf(the_text, the_head,
                &team_names + (unsigned int)teams[page_choice_1].name * 0x14,
                (&component_names)[page_choice_3],
                (&component_names)[page_choice_3]);
            LoadStringA(app_instance, 0x1ede, &title_buffer, 0xff);
            this_tail = (int)&title_buffer;
            show_message(main_window, the_text, this_tail, 0);
            if ((int)newest_part(page_choice_1, page_choice_3) >= (int)newest_part((int)player_team, page_choice_3)) {
                stop_making_part((int)player_team, page_choice_3);
            }
            open_acquire_technology_page();
        }
        else {
            refresh_panel();
        }
    }
    else if (panel_control == 0) {
        close_panel(4);
        show_acquire_part_panel();
    }
}
