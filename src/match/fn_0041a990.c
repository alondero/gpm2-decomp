// MATCH: exact
// Oracle function at virtual address 0x0041a990.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer;
extern int control_pictures;
extern char title_buffer;
extern int page_button_pictures;
extern int main_window;
extern int app_instance;
extern char DAT_00715d78;
extern char DAT_00715d7c;
extern char DAT_00715d80;
extern int control_count;
extern char s_general_edy_00715d6c[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
int ignore_key(void);
int FUN_0041a8f0(void);
int draw_injured_drivers_page(void);
int injured_drivers_page_action(void);
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int dim_control(int param_1, int param_2);
int add_icon_bar(void);

void show_injured_drivers_page(void)
{
    int pp;
    int mm;

    control_pictures = page_button_pictures;
    load_file(s_general_edy_00715d6c, control_pictures, 0x7bc0);
    page_choice_1 = 0;
    page_choice_2 = FUN_0041a8f0();
    if (page_choice_2 == 0) {
        LoadStringA(app_instance, 0x1922, &title_buffer, 0xff);
        pp = (int)&title_buffer;
        LoadStringA(app_instance, 0xce, &text_buffer, 0xff);
        mm = (int)&text_buffer;
        show_message(main_window, mm, pp, 0x30);
    }
    else {
        open_page(draw_injured_drivers_page, injured_drivers_page_action, ignore_key);
        add_control(0, &DAT_00715d78, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
        if (10 < page_choice_2) {
            add_control(1, &DAT_00715d7c, 0x1ae, 0x199, 0, 0x4025, 0, 3, 0);
            add_control(2, &DAT_00715d80, 500, 0x199, 0, 0x4027, 0, 5, 0);
            dim_control(control_count - 2, 0);
        }
        add_icon_bar();
        show_page(0);
    }
}
