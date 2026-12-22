// MATCH: exact
// Oracle function at virtual address 0x00407f50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
typedef unsigned long SIZE_T;

extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e86a0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006f7348;
int FUN_004080c0(void);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);

unsigned int FUN_00407f50(void)
{
    struct frame {
        int caption;
        int title;
        int counter;
        int sizes[14];
    } f;

    f.counter = 0;
    f.sizes[0] = 0x47b80;
    f.sizes[1] = 0xce40;
    f.sizes[2] = 0xa4cc;
    f.sizes[3] = 0xf610;
    f.sizes[4] = 0x9790;
    f.sizes[5] = 64000;
    f.sizes[6] = 0x6780;
    f.sizes[7] = 0xd480;
    f.sizes[8] = 62000;
    f.sizes[9] = 62000;
    f.sizes[10] = 60000;
    f.sizes[0xb] = 62000;
    f.sizes[0xc] = 62000;
    f.sizes[0xd] = 0;
    for (; f.counter < 0xe; f.counter = f.counter + 1) {
        if (f.sizes[f.counter] != 0) {
            (&DAT_006e86a0)[f.counter] = GlobalAlloc(0, f.sizes[f.counter]);
            if ((&DAT_006e86a0)[f.counter] == 0) {
                while (0 < f.counter) {
                    f.counter = f.counter - 1;
                    GlobalFree((HGLOBAL)(&DAT_006e86a0)[f.counter]);
                }
                LoadStringA(DAT_006f7348, 0x12f8, &DAT_006e8a00, 0xff);
                f.title = (int)&DAT_006e8a00;
                LoadStringA(DAT_006f7348, 0x12f7, &DAT_006dace0, 0xff);
                f.caption = (int)&DAT_006dace0;
                FUN_0044d760(0, f.caption, f.title, 0);
                return 0;
            }
        }
        else {
            (&DAT_006e86a0)[f.counter] = 0;
        }
    }
    FUN_004080c0();
    return 1;
}
