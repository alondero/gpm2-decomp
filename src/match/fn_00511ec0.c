// MATCH: exact
// Oracle function at virtual address 0x00511ec0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int unused_0;
extern char weather_now;
extern char target_weather;
extern short two_cars_view_on;
extern unsigned char text_buffer;
extern char text_colour;
extern int app_instance;
extern char s_weat_d_pcx_0071bef0[];
extern char s_weatpic_d_pcx_0071bee0[];
int draw_text(unsigned char *text, int x, int y, int font);
int draw_bevel(unsigned int left, unsigned int top, unsigned int right, int bottom, unsigned int dark, unsigned int light, unsigned char flags);
int load_backdrop(char *name, unsigned int flags);
unsigned int load_page_picture(LPCSTR name, int x, int y, int width, int height, unsigned int flags);
int fill_area(int x, int y, int width, int height, int colour);
int sprintf();

void draw_weather_report_panel(void)
{
    int this_selected;
    char this_name[20];
    int the_table[25];
    char *text_3;
    int i;
    int j;

    the_table[0] = 0;
    the_table[1] = 0;
    the_table[2] = 1;
    the_table[3] = 1;
    the_table[4] = 1;
    the_table[5] = 0;
    the_table[6] = 0;
    the_table[7] = 1;
    the_table[8] = 1;
    the_table[9] = 1;
    the_table[10] = 3;
    the_table[0xb] = 3;
    the_table[0xc] = 2;
    the_table[0xd] = 2;
    the_table[0xe] = 2;
    the_table[0xf] = 3;
    the_table[0x10] = 3;
    the_table[0x11] = 2;
    the_table[0x12] = 2;
    the_table[0x13] = 2;
    the_table[0x14] = 3;
    the_table[0x15] = 3;
    the_table[0x16] = 2;
    the_table[0x17] = 2;
    the_table[0x18] = 2;
    text_colour = 0xb;
    if (two_cars_view_on != 0) {
        sprintf(this_name, s_weatpic_d_pcx_0071bee0, target_weather + 1);
        i = 0x11a;
        j = 0xd4;
        load_page_picture(this_name, 0x115, 0x24, 0x140, 200, 0x14);
    }
    else {
        sprintf(this_name, s_weat_d_pcx_0071bef0, target_weather + 1);
        load_backdrop(this_name, 0x34);
        i = 0xa1;
        j = 0x102;
    }
    fill_area(i, j, 0xa0, 0x10, 0x19);
    draw_bevel(i, j, i + 0xa0, j + 0x10, 0xb, 0xb, 0);
    text_colour = 0xb;
    this_selected = (the_table + ((int)weather_now + 0))[(int)target_weather * 5];
    LoadStringA(app_instance, this_selected + 0x26b6, &text_buffer, 0xff);
    text_3 = (char *)&text_buffer;
    draw_text(text_3, i + 3, j + 1, 0);
}
