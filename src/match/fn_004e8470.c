// MATCH: exact
// Oracle function at virtual address 0x004e8470.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short page_context;
extern int page_choice_1;
extern char text_buffer;
extern int control_pictures;
extern short player_team;
extern char title_buffer;
extern int page_button_pictures;
extern int main_window;
extern int app_instance;
extern short current_year;
extern char s_general_edy_0071aff8[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int show_achievement_page(void);
int FUN_004e85a0(void);
int show_drivers_championship_page(void);
int show_constructors_championship_page(void);
int show_drivers_points_page(void);
int show_past_winners_page(void);

void FUN_004e8470(unsigned int param_1)
{
    struct {
        int message;
        int title;
    } f;

    control_pictures = page_button_pictures;
    load_file(s_general_edy_0071aff8, control_pictures, 0x7bc0);
    page_choice_1 = (int)(short)player_team;
    switch(param_1) {
    case 0:
        show_drivers_championship_page();
        break;
    case 1:
        show_constructors_championship_page();
        break;
    case 2:
        show_drivers_points_page();
        break;
    case 3:
        if ((int)(short)current_year == 0x7cc) {
            LoadStringA(app_instance, 0x9c5, &title_buffer, 0xff);
            f.title = (int)&title_buffer;
            LoadStringA(app_instance, 0x1b92, &text_buffer, 0xff);
            f.message = (int)&text_buffer;
            show_message(main_window, f.message, f.title, 0x30);
        }
        else {
            page_context = 0xffff;
            show_achievement_page();
        }
        break;
    case 4:
        FUN_004e85a0();
        break;
    case 5:
        show_past_winners_page();
        break;
    }
}
