// MATCH: exact
// Oracle function at virtual address 0x00442300.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_00645d02;
extern char DAT_006b6604;
extern char DAT_006b9560;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern unsigned char *country_names;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_centred_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0040bd30(char param_1);
int FUN_004428c0(unsigned int param_1);
unsigned int FUN_00442a60(int param_1, unsigned int param_2);
int FUN_0044af20(int param_1, int param_2, int param_3, int param_4, int param_5);
char * trim_name(char *param_1, char *param_2);

void FUN_00442300(void)
{
    struct frame {
        char *slots[18];
        int counter;
        int y;
        int x;
        int width;
        char text[20];
        int right;
    } f;

    f.right = 0x1d4;
    FUN_0040bd30(0x13);
    FUN_0044af20(0x1cc, 0x32, 0x98, 0x14a, 0);
    for (f.counter = 0; f.counter < 0x14; f.counter = f.counter + 1) {
        text_colour = 0xb;
        f.x = (f.counter % 5) * 0x51 + 0x21;
        f.y = (f.counter / 5 & 3U) * 100 + 0x32;
        trim_name((&country_names)[*(short *)(&DAT_006b6604 + f.counter * 0x94)], f.text);
        draw_centred_text(f.text, f.x + 0x22, f.y + 0x46, 0);
        if (DAT_00645d02 == 7) {
            if (FUN_00442a60((int)player_team, f.counter) == 0) {
                draw_picture(0, f.x + 0xc, f.y + 0xe, 0x28, 0x24, &DAT_006b9560);
            }
        }
    }
    if (DAT_00645d02 == 0) {
        f.y = 0x28;
        text_colour = 0xb;
        LoadStringA(app_instance, 0x1220, &text_buffer, 0xff);
        f.slots[17] = &text_buffer;
        f.width = draw_text(f.slots[17], 0x21, 0x1b, 4);
        LoadStringA(app_instance, 0x1221, &text_buffer, 0xff);
        f.slots[16] = &text_buffer;
        draw_text(f.slots[16], f.width + 4, 0x1b, 4);
        f.y = 0x46;
        LoadStringA(app_instance, 0x3b0c, &text_buffer, 0xff);
        f.slots[15] = &text_buffer;
        draw_text(f.slots[15], f.right, f.y, 4);
        f.y = f.y + 0x10;
        text_colour = 0xdc;
        f.y = f.y + 0x20;
        LoadStringA(app_instance, 0x1222, &text_buffer, 0xff);
        f.slots[14] = &text_buffer;
        draw_text(f.slots[14], f.right, f.y, 0);
        f.y = f.y + 0x20;
        LoadStringA(app_instance, 0x1223, &text_buffer, 0xff);
        f.slots[13] = &text_buffer;
        draw_text(f.slots[13], f.right, f.y, 0);
        f.y = f.y + 0x20;
        LoadStringA(app_instance, 0x1224, &text_buffer, 0xff);
        f.slots[12] = &text_buffer;
        draw_text(f.slots[12], f.right, f.y, 0);
        f.y = f.y + 0x20;
        LoadStringA(app_instance, 0x3b00, &text_buffer, 0xff);
        f.slots[11] = &text_buffer;
        draw_text(f.slots[11], f.right, f.y, 0);
        f.y = f.y + 0x10;
        f.y = f.y + 0x20;
        LoadStringA(app_instance, 0x1227, &text_buffer, 0xff);
        f.slots[10] = &text_buffer;
        draw_text(f.slots[10], f.right, f.y, 0);
        f.y = f.y + 0x10;
        f.y = f.y + 0x20;
        LoadStringA(app_instance, 0x1225, &text_buffer, 0xff);
        f.slots[9] = &text_buffer;
        draw_text(f.slots[9], f.right, f.y, 0);
        f.y = f.y + 0x10;
        LoadStringA(app_instance, 0x1226, &text_buffer, 0xff);
        f.slots[8] = &text_buffer;
        draw_text(f.slots[8], f.right + 0x14, f.y, 0);
    }
    else {
        f.y = 0x26;
        text_colour = 0xb;
        LoadStringA(app_instance, 0x1d88, &text_buffer, 0xff);
        f.slots[7] = &text_buffer;
        draw_text(f.slots[7], 0x21, 0x1b, 4);
        f.y = 0x46;
        text_colour = 0xb;
        LoadStringA(app_instance, 0x3b0c, &text_buffer, 0xff);
        f.slots[6] = &text_buffer;
        draw_text(f.slots[6], f.right, f.y, 4);
        f.y = f.y + 0x10;
        text_colour = 0xdc;
        f.y = f.y + 0x20;
        LoadStringA(app_instance, 0x1d89, &text_buffer, 0xff);
        f.slots[5] = &text_buffer;
        draw_text(f.slots[5], f.right, f.y, 0);
        f.y = f.y + 0x20;
        LoadStringA(app_instance, 0x1223, &text_buffer, 0xff);
        f.slots[4] = &text_buffer;
        draw_text(f.slots[4], f.right, f.y, 0);
        f.y = f.y + 0x20;
        LoadStringA(app_instance, 0x1224, &text_buffer, 0xff);
        f.slots[3] = &text_buffer;
        draw_text(f.slots[3], f.right, f.y, 0);
        f.y = f.y + 0x20;
        LoadStringA(app_instance, 0x3b00, &text_buffer, 0xff);
        f.slots[2] = &text_buffer;
        draw_text(f.slots[2], f.right, f.y, 0);
        f.y = f.y + 0x10;
        f.y = f.y + 0x20;
        LoadStringA(app_instance, 0x1227, &text_buffer, 0xff);
        f.slots[1] = &text_buffer;
        draw_text(f.slots[1], f.right, f.y, 0);
        f.y = f.y + 0x10;
        f.y = f.y + 0x20;
        LoadStringA(app_instance, 0x1d8a, &text_buffer, 0xff);
        f.slots[0] = &text_buffer;
        draw_text(f.slots[0], f.right, f.y, 0);
    }
    FUN_004428c0(0);
}
