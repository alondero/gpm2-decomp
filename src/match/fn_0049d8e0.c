// MATCH: exact
// Oracle function at virtual address 0x0049d8e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char session_type;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);

void draw_times_heading(void)
{
    char *this_slot5;
    char *slot0_2;
    char *slot1_2;
    char *slot2_2;
    char *the_slot6;
    char *slot3_2;
    char *slot4_2;

    text_colour = 10;
    LoadStringA(app_instance, 0x12c2, &text_buffer, 0xff);
    the_slot6 = &text_buffer;
    draw_text(the_slot6, 0x1c, 0x22, 0);
    LoadStringA(app_instance, 0x1bfb, &text_buffer, 0xff);
    this_slot5 = &text_buffer;
    draw_text(this_slot5, 0x2f, 0x22, 0);
    LoadStringA(app_instance, 0x115e, &text_buffer, 0xff);
    slot4_2 = &text_buffer;
    draw_text(slot4_2, 0xa1, 0x22, 0);
    if (session_type == 5) {
        LoadStringA(app_instance, 0x1bfc, &text_buffer, 0xff);
        slot3_2 = &text_buffer;
        draw_text(slot3_2, 0xd7, 0x22, 0);
    }
    else if (session_type == 2) {
        LoadStringA(app_instance, 0x3b3d, &text_buffer, 0xff);
        slot2_2 = &text_buffer;
        draw_text(slot2_2, 0xd7, 0x22, 0);
    }
    else {
        LoadStringA(app_instance, 0x1bfd, &text_buffer, 0xff);
        slot1_2 = &text_buffer;
        draw_text(slot1_2, 0xd7, 0x22, 0);
    }
    LoadStringA(app_instance, 0x922, &text_buffer, 0xff);
    slot0_2 = &text_buffer;
    draw_text(slot0_2, 0x10f, 0x22, 0);
}
