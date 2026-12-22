// MATCH: exact
// Oracle function at virtual address 0x005022e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int unused_0;
extern unsigned char DAT_006515b0;
extern unsigned char DAT_0069d25e;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006ad16c;
extern unsigned char DAT_006b3d4c;
extern unsigned char DAT_006b4780;

void FUN_005022e0(LPCSTR param_1)
{
    struct frame {
        unsigned char local_30 [24];
        unsigned char *local_18;
        int local_14;
        int local_10;
        unsigned int local_c;
        HFILE local_8;
    } f;

    f.local_8 = _lopen(param_1, 0);
    if (f.local_8 != -1) {
        _lread(f.local_8, &f.local_c, 4);
        _lread(f.local_8, &DAT_0069eb30 + f.local_c * 0xe78, 0xe78);
        _lread(f.local_8, &DAT_006515b0 + f.local_c * 0x62, 0x62);
        _lread(f.local_8, &DAT_006b4780 + f.local_c * 0x1b0, 0x90);
        _lread(f.local_8, (LPVOID)((&DAT_006b4780 + f.local_c * 0x1b0) + 0x90), 0x90);
        _lread(f.local_8, (LPVOID)((&DAT_006b4780 + f.local_c * 0x1b0) + 0x120), 0x90);
        _lread(f.local_8, f.local_30, 0x18);
        f.local_18 = f.local_30;
        for (f.local_10 = 0; f.local_10 < 4; f.local_10 = f.local_10 + 1) {
            f.local_c = (unsigned int)*f.local_18;
            f.local_18 = f.local_18 + 1;
            switch(f.local_10) {
            case 0:
                for (f.local_14 = 0; f.local_14 < 5; f.local_14 = f.local_14 + 1) {
                    *(unsigned short *)(&DAT_006b3d4c + f.local_14 * 2 + f.local_c * 0x4c) = (unsigned short)*f.local_18;
                    f.local_18 = f.local_18 + 1;
                }
                break;
            case 1:
                for (f.local_14 = 0; f.local_14 < 5; f.local_14 = f.local_14 + 1) {
                    *(unsigned short *)(&DAT_006ac4fc + f.local_14 * 2 + f.local_c * 0x4c) = (unsigned short)*f.local_18;
                    f.local_18 = f.local_18 + 1;
                }
                break;
            case 2:
                for (f.local_14 = 0; f.local_14 < 5; f.local_14 = f.local_14 + 1) {
                    *(unsigned short *)(&DAT_006ad16c + f.local_14 * 2 + f.local_c * 0x4c) = (unsigned short)*f.local_18;
                    f.local_18 = f.local_18 + 1;
                }
                break;
            case 3:
                for (f.local_14 = 0; f.local_14 < 5; f.local_14 = f.local_14 + 1) {
                    *(unsigned short *)(&DAT_0069d25e + f.local_14 * 2 + f.local_c * 0x4e) = (unsigned short)*f.local_18;
                    f.local_18 = f.local_18 + 1;
                }
                break;
            }
        }
        _lclose(f.local_8);
    }
}
