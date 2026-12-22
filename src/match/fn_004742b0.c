// MATCH: exact
// Oracle function at virtual address 0x004742b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int page_choice_1;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);

void draw_loan_amount_panel(void)
{
    struct {
        char *third;
        char *second;
        char *first;
        int x;
    } s;

    s.x = 0x14;
    if (page_choice_1 == 1) {
        LoadStringA(app_instance, 0x2260, &text_buffer, 0xff);
        s.first = &text_buffer;
        draw_panel_text(s.first, s.x, 0x1e, 0, 0xdc);
        LoadStringA(app_instance, 0x2261, &text_buffer, 0xff);
        s.second = &text_buffer;
        draw_panel_text(s.second, s.x, 0x2a, 0, 0xdc);
    }
    else {
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x2262, &text_buffer, 0xff);
        s.third = &text_buffer;
        draw_panel_text(s.third, 0x14, 0x1e, 0, 0xdc);
    }
}
