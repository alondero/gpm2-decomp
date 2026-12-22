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

void find_credits_pages(void)
{
    int text;

    int local_15;
    int count_j;
    int count_k;
    int bVar1;
    char this_text [4];

    count_j = 0;
    count_k = 0;
    local_15 = 0;
    bVar1 = 0;
    do {
        LoadStringA(app_instance, count_j + 5000, &text_buffer, 0xff);
        text = (int)&text_buffer;
        strncpy(this_text, text, 3);
        if (this_text[0] == '-') {
            *(int *)(&DAT_005b0310 + count_k * 4) = local_15;
            *(int *)(&DAT_005b0240 + count_k * 4) = count_j - local_15;
            count_k = count_k + 1;
            local_15 = count_j + 1;
        }
        else if (this_text[0] == '!') {
            bVar1 = 1;
        }
        count_j = count_j + 1;
    } while (bVar1 == 0);
    DAT_005b0234 = count_k;
    DAT_005b022c = 0;
    _DAT_005b0228 = 0;
}
