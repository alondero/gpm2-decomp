// MATCH: exact
// Oracle function at virtual address 0x00453a20.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern short DAT_00645d02;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_0069f16c;
extern int DAT_006dc704;
extern char s_part_part_d_edy_007176e8[];
unsigned int FUN_00403460(LPCSTR param_1, LPVOID param_2, UINT param_3, char param_4);
int FUN_00456dc0(int param_1, int param_2, unsigned int param_3, unsigned char param_4, int param_5);
unsigned char * FUN_004c9950(int param_1, int param_2);
int sprintf();

void FUN_00453a20(void)
{
    struct {
        int local_20;
        unsigned int local_1c;
        char local_18[20];
    } f;

    for (f.local_20 = 0; f.local_20 < 8; f.local_20 = f.local_20 + 1) {
        sprintf(f.local_18, s_part_part_d_edy_007176e8, f.local_20 + 0xb);
        if (DAT_00645d02 == 6) {
            f.local_1c = FUN_004c9950(DAT_0069c994, f.local_20 + 0xb);
            f.local_1c = (unsigned int)(unsigned char)(&DAT_0069f16c)[(f.local_20 + 0xb) * 0x10 + DAT_0069c994 * 0xe78 + f.local_1c];
        }
        else {
            f.local_1c = FUN_00456dc0(DAT_0069c994, DAT_0069c998, f.local_20 + 0xb, 0, 2);
        }
        FUN_00403460(f.local_18, f.local_20 * 0x14a0 + DAT_006dc704, 0x14a0, f.local_1c);
    }
}
