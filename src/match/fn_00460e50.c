// MATCH: exact
// Oracle function at virtual address 0x00460e50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_0069eb5a;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00715088;
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_0044ad40(int param_1, int param_2, unsigned int param_3);

void FUN_00460e50(void)
{
    struct {
        int jj;
        int mm;
        int local_14;
        int local_10;
        UINT local_c;
        unsigned int local_8;
    } f;

    f.local_10 = 0;
    f.local_14 = 0x32;
    f.local_c = 0x1cca;
    FUN_0044ad40(2, DAT_00715088 - 1, 1);
    LoadStringA(DAT_006f7348, 0x1cd6, &DAT_006dace0, 0xff);
    f.mm = (int)&DAT_006dace0;
    FUN_00406de0(f.mm, 0x14, 0x1e, 0, 0xdc);
    for (; f.local_10 < 6; f.local_10 = f.local_10 + 1) {
        if ((&DAT_0069eb5a)[DAT_006dc7e0 * 0xe78 + f.local_10] == 0) {
            if (f.local_10 == DAT_0069c994) {
                f.local_8 = 0xdc;
            }
            else {
                f.local_8 = 0xb;
            }
            LoadStringA(DAT_006f7348, f.local_c, &DAT_006dace0, 0xff);
            f.jj = (int)&DAT_006dace0;
            FUN_00406de0(f.jj, 0x14, f.local_14, 0, f.local_8);
            f.local_14 = f.local_14 + 0x12;
        }
        f.local_c = f.local_c + 1;
    }
    if (f.local_14 == 0x32) {
        DAT_0069c998 = 1;
    }
}
