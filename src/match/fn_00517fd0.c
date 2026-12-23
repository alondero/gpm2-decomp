// MATCH: exact
// Oracle function at virtual address 0x00517fd0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char weather_now;
extern unsigned char tv_report;
extern char target_weather;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int fill_rectangle(unsigned int left, int top, unsigned int right, int bottom, unsigned int colour);
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, int flags);
int load_backdrop(char *name, unsigned int flags);
int activate_window(int window);
int sprintf();

void draw_tv_report_panel(void)
{
    int local_8[25] = {0, 0, 1, 1, 1, 0, 0, 1, 1, 1, 3, 3, 2, 2, 2, 3, 3, 2, 2, 2, 3, 3, 2, 2, 2};
    int this_top;
    char this_name[20];
    int the_text;

    activate_window(0);
    switch ((int)(unsigned char)tv_report) {
    case 0x14:
        text_colour = 0xb;
        sprintf(this_name, "weat%d.pcx", target_weather + 1);
        load_backdrop(this_name, 0x34);
        this_top = 0x102;
        fill_rectangle(0x9d, this_top, 0x13d, this_top + 0x10, 0x19);
        draw_bevel(0x9d, this_top, 0x13d, this_top + 0x10, 0xb, 0xb, 0);
        text_colour = 0xb;
        LoadStringA(app_instance, (local_8 + ((int)weather_now + 0))[(int)target_weather * 5] + 0x26b6, &text_buffer,
            0xff);
        the_text = (int)&text_buffer;
        draw_text(the_text, 0xa0, this_top + 1, 0);
        break;
    }
}
