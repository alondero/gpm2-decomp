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

extern short DAT_0069eb24;
extern char DAT_006dace0;
extern int DAT_006f7348;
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

    switch ((unsigned char)(&DAT_00716260)[DAT_0069eb24]) {
    case 1:
        LoadStringA(DAT_006f7348, 0x17df, &DAT_006dace0, 0xff);
        frame.case1text = &DAT_006dace0;
        strcpy(param_1, frame.case1text);
        break;
    case 2:
        LoadStringA(DAT_006f7348, 0x17e0, &DAT_006dace0, 0xff);
        frame.case2text = &DAT_006dace0;
        strcpy(param_1, frame.case2text);
        break;
    case 3:
        LoadStringA(DAT_006f7348, 0x17e1, &DAT_006dace0, 0xff);
        frame.case3text = &DAT_006dace0;
        strcpy(param_1, frame.case3text);
        break;
    default:
        LoadStringA(DAT_006f7348, 0x17e2, &DAT_006dace0, 0xff);
        frame.defaulttext = &DAT_006dace0;
        sprintf(param_1, frame.defaulttext, (unsigned int)(unsigned char)(&DAT_00716260)[DAT_0069eb24]);
        break;
    }
    LoadStringA(DAT_006f7348, (unsigned char)(&DAT_00716278)[DAT_0069eb24] + 0x840, &DAT_006dace0, 0xff);
    frame.tailtext = &DAT_006dace0;
    strcat(param_1, frame.tailtext);
    return param_1;
}
