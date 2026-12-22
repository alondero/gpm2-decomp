// MATCH: exact
// Oracle function at virtual address 0x004e5220.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char high_scores;
extern short page_context;
extern char text_buffer;
extern int main_window;
extern int app_instance;
extern int active_control;
extern char s_Grand_Prix_Manager_2_00715030[];
extern char s_records_dat_0071abbc[];
unsigned int save_file(LPCSTR name, LPCCH buffer, UINT size);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(unsigned int flags);
int shade_control(int control, int redraw);
int icon_bar_action(void);
int next_event(void);
int ask_to_play_on(void);
int clear_high_scores(void);
int show_past_winners_page(void);

void high_scores_page_action(void)
{
    int text;

    switch (active_control) {
    case 0:
        break;
    case 1:
        if (page_context == 10) {
            next_event();
        }
        else if (page_context == 0xb) {
            ask_to_play_on();
        }
        else {
            show_past_winners_page();
        }
        break;
    case 2:
        LoadStringA(app_instance, 0x3b84, &text_buffer, 0xff);
        text = (int)&text_buffer;
        if (show_message(main_window, text, s_Grand_Prix_Manager_2_00715030, 1) == 1) {
            shade_control(2, 0);
            clear_high_scores();
            save_file(s_records_dat_0071abbc, &high_scores, 0x3c2);
            show_page(0);
        }
        break;
    default:
        icon_bar_action();
        break;
    }
}
