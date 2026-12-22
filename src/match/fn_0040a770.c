// MATCH: exact
// Oracle function at virtual address 0x0040a770.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char text_buffer;
extern unsigned char title_buffer;
extern int main_window;
extern int app_instance;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int sprintf();

void show_about_message(void)
{
    int the_title;
    int text;
    int title;

    char this_text [400];

    LoadStringA(app_instance, 0x251c, &title_buffer, 0xff);
    the_title = (int)&title_buffer;
    LoadStringA(app_instance, 0x1298, &text_buffer, 0xff);
    text = (int)&text_buffer;
    sprintf(this_text, "%s %s\n\n%s", text, "1.02b", the_title);
    LoadStringA(app_instance, 0x1299, &title_buffer, 0xff);
    title = (int)&title_buffer;
    show_message(main_window, this_text, title, 0x30);
}
