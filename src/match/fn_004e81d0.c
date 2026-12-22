// MATCH: exact
// Oracle function at virtual address 0x004e81d0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int (*DAT_005b42f4)();
extern unsigned char DAT_005bb142;
extern unsigned int DAT_005bb148;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00717610;
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_00475390(unsigned int param_1, int param_2, int param_3);
unsigned char * FUN_004a6370(unsigned int param_1);
int sprintf();

void FUN_004e81d0(void)
{
    struct frame {
        char *title;
        char *format;
        char text[300];
    } f;

    if (DAT_00717610 == 1) {
        if (DAT_005bb142 == ' ') {
            LoadStringA(DAT_006f7348, 7999, &DAT_006dace0, 0xff);
            f.format = &DAT_006dace0;
            sprintf(f.text, f.format, FUN_004a6370(DAT_005bb148));
            LoadStringA(DAT_006f7348, 0x1ede, &DAT_006e8a00, 0xff);
            f.title = &DAT_006e8a00;
            FUN_0044d760(DAT_006e932c, f.text, f.title, 0);
            FUN_00475390((int)DAT_006dc7e0, 0x1b, DAT_005bb148);
        }
        (*DAT_005b42f4)();
    }
}
