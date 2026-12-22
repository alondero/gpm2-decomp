// MATCH: exact
// Oracle function at virtual address 0x0050b460.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

typedef int code();

extern char DAT_0066d3b6;
extern unsigned char session_type;
extern unsigned char DAT_006ac440;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int graphics_buffer;
extern unsigned int app_instance;
extern unsigned int DAT_006f7350;
extern unsigned char DAT_00715080;
extern unsigned char DAT_0071becc;
extern char s_pit_boy_pcx_0071bec0[];
int FUN_00407550(void);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_004112e0(void);
int FUN_00411d80(char *param_1, unsigned int param_2);
int save_screen(void);
int FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_004a2100(code *param_1);
int FUN_0050b630(char *param_1, int param_2, unsigned int param_3);
int strcpy();

void FUN_0050b460(void)
{
    struct {
        int format;
        int step;
        int first_y;
        int x;
        int y;
        int string_id;
        char text[32];
        int coords[6];
    } f;

    f.coords[0] = 0;
    f.coords[1] = 0x1b4;
    f.coords[2] = 0x170;
    f.coords[3] = 0x130;
    f.coords[4] = 0xf0;
    f.coords[5] = 0xb0;
    f.x = 0x80;
    f.first_y = 0x15b;
    f.y = 0x15a;
    f.step = 0;
    if (FUN_004112e0() != 0) {
        FUN_004a2100((void *)FUN_00407550);
    }
    FUN_00411d80(s_pit_boy_pcx_0071bec0, 4);
    if (session_type == 5) {
        for (f.step = 0; f.step < 5; f.step = f.step + 1) {
            draw_picture(f.step + 5, f.coords[5 - f.step], 0x7c, 0x18, 0x1c, graphics_buffer + 20000);
        }
    }
    save_screen();
    DAT_00715080 = 0xff;
    text_colour = 0xb;
    FUN_0050b630(&DAT_006ac440, f.x, f.first_y);
    strcpy(f.text, &DAT_0071becc);
    f.string_id = (unsigned int)session_type * 3 + 0x912;
    for (f.step = 0; f.step < 2; f.step = f.step + 1) {
        f.y = f.y + 0x1a;
        LoadStringA(app_instance, f.string_id++, &text_buffer, 0xff);
        f.format = (int)&text_buffer;
        FUN_0050b630(f.format, f.x, f.y);
    }
    FUN_00427b70(f.x, f.y + 0x16, 0x14, 0x14, 0xb);
    draw_picture(DAT_0066d3b6 + 0x4e, f.x, f.y + 0x16, 0x14, 0x14, DAT_006f7350);
}
