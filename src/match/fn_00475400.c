// MATCH: exact
// Oracle function at virtual address 0x00475400.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strchr strchr_hidden
#include <windows.h>
#undef sprintf
#undef strchr

extern unsigned char text_buffer;
extern unsigned int app_instance;
int sprintf();
int strchr();

char * date_text(char *text_2, unsigned int day, int month, int year)
{
    int text;

    LoadStringA(app_instance, month + 0x834, &text_buffer, 0xff);
    text = (int)&text_buffer;
    sprintf(text_2, "%d %s", day, text);
    sprintf(strchr(text_2, 0), " %.2d", year % 100);
    return text_2;
}
