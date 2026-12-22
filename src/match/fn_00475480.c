// MATCH: exact
// Oracle function at virtual address 0x00475480.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcat
#undef strcpy

extern short race_index;
extern char text_buffer;
extern int app_instance;
extern char DAT_00716260;
extern char DAT_00716278;
int sprintf();
int strcat();
int strcpy();

char * race_of_month_text(char *text)
{
    char *defaulttext_3;
    char *this_case3text;
    char *this_case2text;
    char *this_tailtext;
    char *the_case1text;

    switch ((unsigned char)(&DAT_00716260)[race_index]) {
    case 1:
        LoadStringA(app_instance, 0x17df, &text_buffer, 0xff);
        the_case1text = &text_buffer;
        strcpy(text, the_case1text);
        break;
    case 2:
        LoadStringA(app_instance, 0x17e0, &text_buffer, 0xff);
        this_case2text = &text_buffer;
        strcpy(text, this_case2text);
        break;
    case 3:
        LoadStringA(app_instance, 0x17e1, &text_buffer, 0xff);
        this_case3text = &text_buffer;
        strcpy(text, this_case3text);
        break;
    default:
        LoadStringA(app_instance, 0x17e2, &text_buffer, 0xff);
        defaulttext_3 = &text_buffer;
        sprintf(text, defaulttext_3, (unsigned int)(unsigned char)(&DAT_00716260)[race_index]);
        break;
    }
    LoadStringA(app_instance, (unsigned char)(&DAT_00716278)[race_index] + 0x840, &text_buffer, 0xff);
    this_tailtext = &text_buffer;
    strcat(text, this_tailtext);
    return text;
}
