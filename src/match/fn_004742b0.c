// MATCH: exact
// Oracle function at virtual address 0x004742b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int page_choice_1;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);

void draw_loan_amount_panel(void)
{
    char *first_7;
    int i;
    char *the_second;
    char *this_third;

    i = 0x14;
    if (page_choice_1 == 1) {
        LoadStringA(app_instance, 0x2260, &text_buffer, 0xff);
        first_7 = &text_buffer;
        draw_panel_text(first_7, i, 0x1e, 0, 0xdc);
        LoadStringA(app_instance, 0x2261, &text_buffer, 0xff);
        the_second = &text_buffer;
        draw_panel_text(the_second, i, 0x2a, 0, 0xdc);
    }
    else {
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x2262, &text_buffer, 0xff);
        this_third = &text_buffer;
        draw_panel_text(this_third, 0x14, 0x1e, 0, 0xdc);
    }
}
