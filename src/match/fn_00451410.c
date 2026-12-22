// MATCH: exact
// Oracle function at virtual address 0x00451410.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

extern unsigned int DAT_00692f64;
extern unsigned int DAT_00692f68;
extern unsigned int DAT_00695f0c;
extern unsigned char text_buffer;
extern char text_colour;
extern unsigned int main_window;
extern unsigned int app_instance;
extern unsigned int DAT_00717614;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int text_width(int param_1, unsigned int param_2);
int FUN_00407de0(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6, unsigned char param_7);
int FUN_004082b0(int param_1, int param_2, int param_3, int param_4, unsigned char param_5);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int strcpy();

void FUN_00451410(void)
{
    struct {
        int hidden;
        int width;
        int oldcolor;
        char buffer[100];
    } local_70;

    local_70.oldcolor = text_colour;
    LoadStringA(app_instance, DAT_00695f0c + 0x2580, &text_buffer, 0xff);
    local_70.hidden = (int)&text_buffer;
    strcpy(local_70.buffer, local_70.hidden);
    local_70.width = text_width(local_70.buffer, 0) + 10;
    FUN_004082b0(DAT_00692f64, DAT_00692f68 + 0x14, local_70.width + 2, 0x1e, 1);
    FUN_00409ad0(DAT_00692f64, DAT_00692f68 + 0x14, local_70.width, 0x12, 0);
    FUN_00407de0(DAT_00692f64, DAT_00692f68 + 0x14, local_70.width + DAT_00692f64 - 1, DAT_00692f68 + 0x25, 10, 10,
        0);
    text_colour = 10;
    draw_text(local_70.buffer, DAT_00692f64 + 5, DAT_00692f68 + 0x16, 0);
    show_area(DAT_00692f64, DAT_00692f68 + 0x14, local_70.width, 0x14);
    DAT_00717614 = 1;
    KillTimer(main_window, 0xc);
}
