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

char * FUN_00475480(char *param_1)
{
    struct {
        char *tailtext;
        char *defaulttext;
        char *case3text;
        char *case2text;
        char *case1text;
    } frame;

    switch ((unsigned char)(&DAT_00716260)[race_index]) {
    case 1:
        LoadStringA(app_instance, 0x17df, &text_buffer, 0xff);
        frame.case1text = &text_buffer;
        strcpy(param_1, frame.case1text);
        break;
    case 2:
        LoadStringA(app_instance, 0x17e0, &text_buffer, 0xff);
        frame.case2text = &text_buffer;
        strcpy(param_1, frame.case2text);
        break;
    case 3:
        LoadStringA(app_instance, 0x17e1, &text_buffer, 0xff);
        frame.case3text = &text_buffer;
        strcpy(param_1, frame.case3text);
        break;
    default:
        LoadStringA(app_instance, 0x17e2, &text_buffer, 0xff);
        frame.defaulttext = &text_buffer;
        sprintf(param_1, frame.defaulttext, (unsigned int)(unsigned char)(&DAT_00716260)[race_index]);
        break;
    }
    LoadStringA(app_instance, (unsigned char)(&DAT_00716278)[race_index] + 0x840, &text_buffer, 0xff);
    frame.tailtext = &text_buffer;
    strcat(param_1, frame.tailtext);
    return param_1;
}
