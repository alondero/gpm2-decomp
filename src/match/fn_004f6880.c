// MATCH: exact
// Oracle function at virtual address 0x004f6880.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int network_player;
extern unsigned char text_buffer;
extern unsigned int app_instance;
extern char s_racepan2_pcx_0071b358[];
extern char s_racepan2_pcx_0071b368[];
int no_key_action(void);
unsigned int load_page_picture(LPCSTR name, int x, int y, int width, int height, unsigned int flags);
int save_screen(void);
int show_page(unsigned int flags);
int draw_race_name_bar(void);
int draw_zone_strip(void);
int draw_telemetry_window(void);
int draw_course_window(void);
int draw_course(void);
unsigned int open_window(int kind, unsigned int place, char *title, unsigned int flags, unsigned int draw, unsigned int handler, unsigned int key_handler);
int send_race_action(unsigned int to_one, unsigned int car, unsigned int action, unsigned int param_4, unsigned int param_5);

void open_telemetry_windows(void)
{
    int the_first[4];
    int this_second[4];
    int the_cache_second;
    int this_cache_first;

    the_first[0] = 0x80000000;
    the_first[1] = 0x80000000;
    the_first[2] = 0x13a;
    the_first[3] = 0xe2;
    this_second[0] = 0x80000000;
    this_second[1] = 0x80000000;
    this_second[2] = 0x13a;
    this_second[3] = 0xe2;
    LoadStringA(app_instance, 0x25ef, &text_buffer, 0xff);
    this_cache_first = (int)&text_buffer;
    if (open_window(3, the_first, this_cache_first, 0x24, draw_telemetry_window, no_key_action, 0) != 0) {
        send_race_action(0, 0, 0xc, 1, network_player);
        load_page_picture(s_racepan2_pcx_0071b358, 0, 0, 0x280, 0x1cc, 0x14);
        draw_zone_strip();
        save_screen();
        show_page(0);
    }
    LoadStringA(app_instance, 0x25f0, &text_buffer, 0xff);
    the_cache_second = (int)&text_buffer;
    if (open_window(7, this_second, the_cache_second, 0x24, draw_course_window, no_key_action, 0) != 0) {
        send_race_action(0, 0, 0xc, 5, network_player);
        load_page_picture(s_racepan2_pcx_0071b368, 0, 0, 0x280, 0x1cc, 0x14);
        draw_race_name_bar();
        draw_course();
        save_screen();
        show_page(0);
    }
}
