// MATCH: exact
// Oracle function at virtual address 0x004733b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned int app_instance;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_page_background(char background);
int draw_loan_details(void);

void draw_bank_loans_page(void)
{
    int x_2;
    int text;
    int the_text;

    draw_page_background(0x18);
    LoadStringA(app_instance, 0x3afe, &text_buffer, 0xff);
    text = (int)&text_buffer;
    x_2 = draw_panel_text(text, 0x1e, 0x40, 4, 0xb) + 10;
    LoadStringA(app_instance, 0x3aff, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    draw_panel_text(the_text, x_2, 0x40, 6, 0xb);
    draw_loan_details();
}
