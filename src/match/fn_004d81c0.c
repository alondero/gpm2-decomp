// MATCH: exact
// Oracle function at virtual address 0x004d81c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char DAT_005beb96;
extern char DAT_005beb9a;
extern char DAT_005beb9e;
extern char DAT_005beba2;
extern char mail_count;
extern int page_choice_2;
extern int page_choice_3;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char title_buffer;
extern int main_window;
extern int app_instance;
extern int active_control;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(int flags);
int dim_control(int control, int redraw);
int undim_control(int control, int redraw);
int show_sponsor_deal_page(int block, unsigned int position, unsigned int amount, unsigned char races);
int next_event(void);
int show_new_mail_page(void);
int enable_sponsor_reply(int team, int message, unsigned int control);

void new_mail_page_action(void)
{
    int team;
    char *text;
    char *the_title;

    team = (int)player_team;
    switch(active_control) {
    case 0:
        break;
    case 1:
        page_choice_3 = page_choice_3 + 1;
        if (*(short *)(&mail_count + player_team * 2) - 1 <= page_choice_3) {
            dim_control(1, 0);
        }
        page_choice_2 = (int)*(short *)(&mail_count + player_team * 2) | page_choice_3 << 8;
        undim_control(2, 0);
        enable_sponsor_reply((int)player_team, page_choice_3, 3);
        show_page(0);
        break;
    case 2:
        page_choice_3 = page_choice_3 - 1;
        if (page_choice_3 <= 0) {
            dim_control(2, 0);
        }
        page_choice_2 = (int)*(short *)(&mail_count + player_team * 2) | page_choice_3 << 8;
        undim_control(1, 0);
        enable_sponsor_reply((int)player_team, page_choice_3, 3);
        show_page(0);
        break;
    case 3:
        show_sponsor_deal_page(*(unsigned int *)(&DAT_005beb96 + (team * 1) * 0xb7c + page_choice_3 * 0x2a),
            *(unsigned int *)(&DAT_005beb9a + (team * 1) * 0xb7c + page_choice_3 * 0x2a),
            *(unsigned int *)(&DAT_005beb9e + (team * 1) * 0xb7c + page_choice_3 * 0x2a),
            *(unsigned int *)(&DAT_005beba2 + (team * 1) * 0xb7c + page_choice_3 * 0x2a));
        break;
    case 4:
        LoadStringA(app_instance, 0x9f9, &title_buffer, 0xff);
        the_title = &title_buffer;
        LoadStringA(app_instance, 0x23a3, &text_buffer, 0xff);
        text = &text_buffer;
        if (show_message(main_window, text, the_title, 0x31) == 1) {
            *(unsigned short *)(&mail_count + player_team * 2) = 0;
            show_new_mail_page();
        }
        break;
    case 5:
        next_event();
        break;
    }
}
