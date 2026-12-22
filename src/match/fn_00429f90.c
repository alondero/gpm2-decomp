// MATCH: exact
// Oracle function at virtual address 0x00429f90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_00645d02;
extern char text_buffer;
extern char text_colour;
extern int app_instance;
extern char s_mtcstrip_pcx_00715f44[];
int draw_centred_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int load_backdrop(char *param_1, unsigned int param_2);

void FUN_00429f90(void)
{
    int pp;
    int ff;

    pp = text_colour;
    if (DAT_00645d02 != 10) {
    }
    else {
        load_backdrop(s_mtcstrip_pcx_00715f44, 0x24);
        text_colour = 10;
        LoadStringA(app_instance, 0x2210, &text_buffer, 0xff);
        ff = (int)&text_buffer;
        draw_centred_text(ff, 300, 4, 7);
    }
}
