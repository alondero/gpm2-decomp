// MATCH: exact
// Oracle function at virtual address 0x00443a50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006b6604;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char *country_names;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_centred_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0040bd30(char param_1);
int FUN_004428f0(int param_1);
int FUN_00443bd0(int param_1, int param_2);
int FUN_0044af20(int param_1, int param_2, int param_3, int param_4, int param_5);
char * trim_name(char *param_1, char *param_2);

void FUN_00443a50(void)
{
    struct {
        int ff2;
        int ff1;
        int counter;
        int y;
        int x;
        char buf[32];
    } s;

    FUN_0040bd30(0x13);
    FUN_0044af20(0x1cc, 0x32, 0x98, 0x14a, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3af3, &text_buffer, 0xff);
    s.ff1 = (int)&text_buffer;
    draw_text(s.ff1, 0x1d1, 0x38, 0);
    LoadStringA(app_instance, 0x3af2, &text_buffer, 0xff);
    s.ff2 = (int)&text_buffer;
    draw_text(s.ff2, 0x21, 0x14, 4);
    text_colour = 0xb;
    for (s.counter = 0; s.counter < 0x14; s.counter = s.counter + 1) {
        s.x = (s.counter % 5) * 0x51 + 0x21;
        s.y = (s.counter / 5 & 3U) * 100 + 0x32;
        trim_name((&country_names)[*(short *)(&DAT_006b6604 + s.counter * 0x94)], s.buf);
        draw_centred_text(s.buf, s.x + 0x22, s.y + 0x46, 0);
    }
    for (s.counter = 0; s.counter < 0x10; s.counter = s.counter + 2 - 1) {
        FUN_00443bd0(s.counter, 0);
    }
    FUN_004428f0(1);
}
