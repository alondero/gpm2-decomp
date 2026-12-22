// MATCH: exact
// Oracle function at virtual address 0x004a8f30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int network_player;
extern unsigned int network_mode;
extern unsigned short DAT_00651b48;
extern unsigned char DAT_0067db30;
extern unsigned int common_button_pictures;
extern unsigned int control_pictures;
extern unsigned int main_window;
extern unsigned int control_count;
extern unsigned char DAT_00718c44;
extern char s_dumgame_pcx_00718c38[];
int no_key_action(void);
int load_backdrop(char *param_1, unsigned int param_2);
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int disable_control(int param_1);
int draw_session_times_page(void);
int draw_qualifying_times_page(void);
int qualifying_times_page_action(void);
int close_windows(void);
int store_window(int param_1, unsigned int param_2);
HCURSOR set_cursor(LPCSTR param_1);
int FUN_00523130(void);

void show_qualifying_times_page(int param_1)
{
    int local_8;

    close_windows();
    if (network_mode != 0) {
        FUN_00523130();
    }
    load_backdrop(s_dumgame_pcx_00718c38, 0x104);
    for (local_8 = 0; local_8 < 0x27; local_8 = local_8 + 1) {
        *(unsigned int *)(&DAT_0067db30 + local_8 * 4) = 0;
    }
    control_pictures = common_button_pictures;
    if ((network_mode != 0) && (network_player != 0)) {
        open_page(draw_qualifying_times_page, qualifying_times_page_action, no_key_action);
    }
    else {
        open_page(draw_session_times_page, qualifying_times_page_action, no_key_action);
    }
    add_control(2, &DAT_00718c44, 0x23a, 0x199, 2, 0x400d, 1, 5, 0);
    if (param_1 != 0) {
        disable_control(control_count - 1);
        set_cursor((LPCSTR)0x7f02);
    }
    show_page(0);
    DAT_00651b48 = (unsigned short)param_1;
    store_window(0, main_window);
    FUN_00523130();
}
