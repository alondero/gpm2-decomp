// MATCH: exact
// Oracle function at virtual address 0x0045d700.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_page_background(char param_1);
int FUN_00457ed0(int param_1, int param_2);
int FUN_0045e230(char param_1);

void draw_wind_tunnel_page(void)
{
    struct {
        unsigned char *third;
        unsigned char *second;
        unsigned char *first;
    } local;

    draw_page_background(0x35);
    FUN_00457ed0(1, 0);
    FUN_0045e230(0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3b12, &text_buffer, 0xff);
    local.first = &text_buffer;
    draw_text(local.first, 0x1e, 0x47, 4);
    LoadStringA(app_instance, 0x1a90, &text_buffer, 0xff);
    local.second = &text_buffer;
    draw_text(local.second, 0x1e, 0x62, 0);
    LoadStringA(app_instance, 0x1a91, &text_buffer, 0xff);
    local.third = &text_buffer;
    draw_text(local.third, 0x1e, 0x7e, 0);
}
