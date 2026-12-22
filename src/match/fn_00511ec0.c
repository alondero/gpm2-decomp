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
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_bevel(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6, unsigned char param_7);
int load_backdrop(char *param_1, unsigned int param_2);
unsigned int load_page_picture(LPCSTR param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6);
int fill_area(int param_1, int param_2, int param_3, int param_4, int param_5);
int sprintf();

void draw_weather_report_panel(void)
{
#pragma pack(push, 1)
    struct {
        char *text;
        int y;
        int x;
        int table [25];
        char name [20];
        int selected;
    } f;
#pragma pack(pop)

    f.table[0] = 0;
    f.table[1] = 0;
    f.table[2] = 1;
    f.table[3] = 1;
    f.table[4] = 1;
    f.table[5] = 0;
    f.table[6] = 0;
    f.table[7] = 1;
    f.table[8] = 1;
    f.table[9] = 1;
    f.table[10] = 3;
    f.table[0xb] = 3;
    f.table[0xc] = 2;
    f.table[0xd] = 2;
    f.table[0xe] = 2;
    f.table[0xf] = 3;
    f.table[0x10] = 3;
    f.table[0x11] = 2;
    f.table[0x12] = 2;
    f.table[0x13] = 2;
    f.table[0x14] = 3;
    f.table[0x15] = 3;
    f.table[0x16] = 2;
    f.table[0x17] = 2;
    f.table[0x18] = 2;
    text_colour = 0xb;
    if (two_cars_view_on != 0) {
        sprintf(f.name, s_weatpic_d_pcx_0071bee0, target_weather + 1);
        f.x = 0x11a;
        f.y = 0xd4;
        load_page_picture(f.name, 0x115, 0x24, 0x140, 200, 0x14);
    }
    else {
        sprintf(f.name, s_weat_d_pcx_0071bef0, target_weather + 1);
        load_backdrop(f.name, 0x34);
        f.x = 0xa1;
        f.y = 0x102;
    }
    fill_area(f.x, f.y, 0xa0, 0x10, 0x19);
    draw_bevel(f.x, f.y, f.x + 0xa0, f.y + 0x10, 0xb, 0xb, 0);
    text_colour = 0xb;
    f.selected = (f.table + ((int)weather_now + 0))[(int)target_weather * 5];
    LoadStringA(app_instance, f.selected + 0x26b6, &text_buffer, 0xff);
    f.text = (char *)&text_buffer;
    draw_text(f.text, f.x + 3, f.y + 1, 0);
}
