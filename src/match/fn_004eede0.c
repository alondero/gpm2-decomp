// MATCH: exact
// Oracle function at virtual address 0x004eede0.

#define WIN32_LEAN_AND_MEAN
#define strncpy strncpy_hidden
#include <windows.h>
#undef strncpy

extern unsigned int DAT_005b022c;
extern unsigned int DAT_005b0234;
extern unsigned char DAT_005b0240;
extern unsigned char DAT_005b0310;
extern unsigned char text_buffer;
extern unsigned int app_instance;
extern unsigned int _DAT_005b0228;
int strncpy();

void FUN_004eede0(void)
{
    int text;

    struct {
        int count;
        int count_2;
        int bVar1;
        int local_c;
    } s;
    char this_text [4];

    s.count_2 = 0;
    s.count = 0;
    s.local_c = 0;
    s.bVar1 = 0;
    do {
        LoadStringA(app_instance, s.count_2 + 5000, &text_buffer, 0xff);
        text = (int)&text_buffer;
        strncpy(this_text, text, 3);
        if (this_text[0] == '-') {
            *(int *)(&DAT_005b0310 + s.count * 4) = s.local_c;
            *(int *)(&DAT_005b0240 + s.count * 4) = s.count_2 - s.local_c;
            s.count = s.count + 1;
            s.local_c = s.count_2 + 1;
        }
        else if (this_text[0] == '!') {
            s.bVar1 = 1;
        }
        s.count_2 = s.count_2 + 1;
    } while (s.bVar1 == 0);
    DAT_005b0234 = s.count;
    DAT_005b022c = 0;
    _DAT_005b0228 = 0;
}
