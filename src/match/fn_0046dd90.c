// MATCH: exact
// Oracle function at virtual address 0x0046dd90.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char DAT_0069ced4;
extern unsigned char DAT_0069f16c;
extern unsigned char DAT_006b2250;
extern unsigned char DAT_006b47ae;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
int FUN_00406e20(unsigned char param_1);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_00456dc0(int param_1, int param_2, unsigned int param_3, unsigned char param_4, int param_5);
unsigned int FUN_0045bae0(int param_1, int param_2, int param_3, int param_4, int param_5);
unsigned int FUN_0045c000(int param_1, int param_2);
int FUN_0046daa0(int param_1, int param_2);
unsigned int FUN_0046db80(int param_1, int param_2, unsigned int param_3);
int FUN_0046ec20(void);
unsigned char * FUN_004a6370(unsigned int param_1);
unsigned int FUN_004ce400(unsigned int param_1, unsigned int param_2, int param_3);
int sprintf();

void FUN_0046dd90(int param_1, int param_2, int param_3, int param_4)
{
    struct frame {
        int cached_title;
        int cached_format;
        int local_dc;
        int local_d8;
        int local_d4;
        int iVar1;
        char local_cc [200];
    } f;

    f.local_d8 = 0;
    f.local_d4 = 0;
    for (f.local_dc = param_3; f.local_dc < param_4; f.local_dc = f.local_dc + 1) {
        if ((FUN_004ce400(param_1, param_2, f.local_dc) != 0) &&
            (*(short *)(&DAT_006b47ae + param_2 * 0x90 + param_1 * 0x1b0 + f.local_dc * 2) != 100)) {
            f.iVar1 = FUN_00456dc0(param_1, param_2, f.local_dc, 0, 2);
            f.local_d8 = f.local_d8 + *(int *)(&DAT_006b2250 + (f.local_dc * 0x10 + f.iVar1) * 6);
            f.local_d4 = f.local_d4 + 10;
        }
    }
    if (FUN_0046db80(param_1, f.local_d4, f.local_d8) != 0) {
        LoadStringA(DAT_006f7348, 0x26fc, &DAT_006dace0, 0xff);
        f.cached_format = (int)&DAT_006dace0;
        sprintf(f.local_cc, (char *)f.cached_format, FUN_004a6370(f.local_d8));
        LoadStringA(DAT_006f7348, 0x26fa, &DAT_006e8a00, 0xff);
        f.cached_title = (int)&DAT_006e8a00;
        if (FUN_0044d760(DAT_006e932c, f.local_cc, (char *)f.cached_title, 1) == 1) {
            for (f.local_dc = param_3; f.local_dc < param_4; f.local_dc = f.local_dc + 1) {
                if ((FUN_004ce400(param_1, param_2, f.local_dc) != 0) &&
                    (*(short *)(&DAT_006b47ae + param_2 * 0x90 + param_1 * 0x1b0 + f.local_dc * 2) != 100)) {
                    f.iVar1 = FUN_00456dc0(param_1, param_2, f.local_dc, 0, 2);
                    if (FUN_0045bae0(param_1, param_2, f.local_dc, f.iVar1, 0) == 0) {
                        if (FUN_0045c000(param_1, (int)(unsigned char)(&DAT_0069f16c + (param_1 * 0x39e * 4 + (&f.iVar1)[0]))[f.local_dc * 0x10]) != 0) {
                            FUN_0045bae0(param_1, param_2, f.local_dc, (int)(unsigned char)(&DAT_0069f16c + ((int)(char)(&DAT_0069ced4)[f.local_dc] + param_1 * 0xe78))[f.local_dc * 0x10], 0);
                        }
                    }
                }
            }
            FUN_0046daa0(param_1, param_2);
            FUN_00406e20(4);
            FUN_0046ec20();
        }
    }
}
