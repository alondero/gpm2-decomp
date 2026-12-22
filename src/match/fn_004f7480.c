// MATCH: exact
// Oracle function at virtual address 0x004f7480.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int network_player;
extern unsigned char text_buffer;
extern unsigned int app_instance;
extern char s_racepan_pcx_0071b378[];
int no_key_action(void);
unsigned int load_page_picture(LPCSTR name, int x, int y, int width, int height, unsigned int flags);
int save_screen(void);
int show_page(unsigned int flags);
int draw_positions_window(void);
unsigned int open_window(int kind, unsigned int place, char *title, unsigned int flags, unsigned int draw, unsigned int handler, unsigned int key_handler);
int send_race_action(unsigned int to_one, unsigned int car, unsigned int action, unsigned int param_4, unsigned int param_5);

void open_positions_window(void)
{
    unsigned int local_8;
    unsigned int local_2;
    unsigned int text_4;
    unsigned int local_1;
    unsigned int the_place;

    the_place = 0x80000000;
    local_2 = 0x80000000;
    local_1 = 0x13a;
    local_8 = 0xe2;
    LoadStringA(app_instance, 0x25f1, &text_buffer, 0xff);
    text_4 = (unsigned int)&text_buffer;
    if (open_window(5, &the_place, text_4, 0x24, draw_positions_window, no_key_action, 0) != 0) {
        send_race_action(0, 0, 0xc, 3, network_player);
        load_page_picture(s_racepan_pcx_0071b378, 0, 0, 0x280, 0x1cc, 0x14);
        save_screen();
        show_page(0);
    }
}
