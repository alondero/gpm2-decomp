// MATCH: exact
// Oracle function at virtual address 0x004eecc0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

extern unsigned char DAT_005b0230;
extern unsigned short roll_y;
extern unsigned char text_buffer;
extern unsigned int app_instance;
int draw_aligned_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned char param_6);
int upper_case(unsigned char *param_1);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int strcpy();

void FUN_004eecc0(void)
{
    int ww;

    int jj;
    int mm;
    char pp [100];

    mm = (unsigned int)roll_y;
    jj = (unsigned int)DAT_005b0230;
    while ((mm < 0x168) && (jj < 0x6a)) {
        LoadStringA(app_instance, jj + 5000, &text_buffer, 0xff);
        ww = (int)&text_buffer;
        strcpy(pp, ww);
        upper_case(pp);
        draw_aligned_text(pp, 0x14, mm, 0xdc, 0, 0);
        mm = mm + 0x23;
        jj = jj + 1;
    }
    roll_y = roll_y - 4;
    if (roll_y < 0x28) {
        roll_y = roll_y + 0x23;
        (DAT_005b0230)++;
        if (DAT_005b0230 == 0x6a) {
            roll_y = 0x168;
            DAT_005b0230 = 0;
        }
    }
    show_area(0, 0, 0x280, 0x1cc);
}
