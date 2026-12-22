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
extern char s_1_02b_00715414[];
extern char s__s__s__s_0071541c[];
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int sprintf();

void FUN_0040a770(void)
{
    int iVar1;
    int ff;
    int ss;

    char local_194 [400];

    LoadStringA(app_instance, 0x251c, &title_buffer, 0xff);
    iVar1 = (int)&title_buffer;
    LoadStringA(app_instance, 0x1298, &text_buffer, 0xff);
    ff = (int)&text_buffer;
    sprintf(local_194, s__s__s__s_0071541c, ff, s_1_02b_00715414, iVar1);
    LoadStringA(app_instance, 0x1299, &title_buffer, 0xff);
    ss = (int)&title_buffer;
    FUN_0044d760(main_window, local_194, ss, 0x30);
}
