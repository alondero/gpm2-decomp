// MATCH: exact
// Oracle function at virtual address 0x004a8f30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int network_player;
extern unsigned int network_mode;
extern unsigned short qualifying_is_over;
extern unsigned char DAT_0067db30;
extern unsigned int common_button_pictures;
extern unsigned int control_pictures;
extern unsigned int main_window;
extern unsigned int control_count;
extern unsigned char DAT_00718c44;
extern char s_dumgame_pcx_00718c38[];
int no_key_action(void);
int load_backdrop(char *name, unsigned int flags);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int disable_control(int control);
int draw_session_times_page(void);
int draw_qualifying_times_page(void);
int qualifying_times_page_action(void);
int close_windows(void);
int store_window(int window, unsigned int handle);
HCURSOR set_cursor(LPCSTR cursor_id);
int remove_system_menu(void);

void show_qualifying_times_page(int busy)
{
    int i;

    close_windows();
    if (network_mode != 0) {
        remove_system_menu();
    }
    load_backdrop(s_dumgame_pcx_00718c38, 0x104);
    for (i = 0; i < 0x27; i = i + 1) {
        *(unsigned int *)(&DAT_0067db30 + i * 4) = 0;
    }
    control_pictures = common_button_pictures;
    if ((network_mode != 0) && (network_player != 0)) {
        open_page(draw_qualifying_times_page, qualifying_times_page_action, no_key_action);
    }
    else {
        open_page(draw_session_times_page, qualifying_times_page_action, no_key_action);
    }
    add_control(2, &DAT_00718c44, 0x23a, 0x199, 2, 0x400d, 1, 5, 0);
    if (busy != 0) {
        disable_control(control_count - 1);
        set_cursor((LPCSTR)0x7f02);
    }
    show_page(0);
    qualifying_is_over = (unsigned short)busy;
    store_window(0, main_window);
    remove_system_menu();
}
