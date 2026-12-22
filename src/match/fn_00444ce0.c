// MATCH: exact
// Oracle function at virtual address 0x00444ce0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern char text_colour;
extern int app_instance;
extern char s_mtcstrip_pcx_00717288[];
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);
int load_backdrop(char *name, unsigned int flags);
int save_screen(void);
int draw_main_button(int button);

void draw_main_picture_page(void)
{
    int the_text;

    int i;

    i = 0;
    draw_page_background(0x2d);
    save_screen();
    load_backdrop(s_mtcstrip_pcx_00717288, 0x24);
    for (; i < 0xb; i = i + 1) {
        draw_main_button(i);
    }
    text_colour = 10;
    LoadStringA(app_instance, 0x1248, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    draw_text(the_text, 10, 3, 7);
}
