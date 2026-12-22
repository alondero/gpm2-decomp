// MATCH: exact
// Oracle function at virtual address 0x0049d8e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char session_type;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);

void FUN_0049d8e0(void)
{
    struct {
        char *slot0;
        char *slot1;
        char *slot2;
        char *slot3;
        char *slot4;
        char *slot5;
        char *slot6;
    } s;

    text_colour = 10;
    LoadStringA(app_instance, 0x12c2, &text_buffer, 0xff);
    s.slot6 = &text_buffer;
    draw_text(s.slot6, 0x1c, 0x22, 0);
    LoadStringA(app_instance, 0x1bfb, &text_buffer, 0xff);
    s.slot5 = &text_buffer;
    draw_text(s.slot5, 0x2f, 0x22, 0);
    LoadStringA(app_instance, 0x115e, &text_buffer, 0xff);
    s.slot4 = &text_buffer;
    draw_text(s.slot4, 0xa1, 0x22, 0);
    if (session_type == 5) {
        LoadStringA(app_instance, 0x1bfc, &text_buffer, 0xff);
        s.slot3 = &text_buffer;
        draw_text(s.slot3, 0xd7, 0x22, 0);
    }
    else if (session_type == 2) {
        LoadStringA(app_instance, 0x3b3d, &text_buffer, 0xff);
        s.slot2 = &text_buffer;
        draw_text(s.slot2, 0xd7, 0x22, 0);
    }
    else {
        LoadStringA(app_instance, 0x1bfd, &text_buffer, 0xff);
        s.slot1 = &text_buffer;
        draw_text(s.slot1, 0xd7, 0x22, 0);
    }
    LoadStringA(app_instance, 0x922, &text_buffer, 0xff);
    s.slot0 = &text_buffer;
    draw_text(s.slot0, 0x10f, 0x22, 0);
}
