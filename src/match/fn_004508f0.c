// MATCH: exact
// Oracle function at virtual address 0x004508f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_00690a04;
extern int DAT_00692f64;
extern int DAT_00692f68;
extern unsigned char DAT_00692f74;
extern unsigned char DAT_00692f78;
extern unsigned char DAT_00692f90;
extern unsigned char DAT_00692f94;
extern unsigned char DAT_00692f9c;
extern unsigned char DAT_00692fac;
extern int DAT_00695ef4;
extern int DAT_00695f0c;
extern unsigned char DAT_006b4748;
extern unsigned char DAT_006b4757;
extern int DAT_006e932c;
extern int DAT_0071760c;
extern int DAT_00717614;
extern int _DAT_006909f8;
int FUN_0044e9c0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_0044fce0(void);
int FUN_00450a70(void);

void FUN_004508f0(int param_1, int param_2)
{
    int local_8;

    local_8 = 0;
    DAT_00690a04 = 1;
    FUN_00450a70();
    if (DAT_006b4757 == 1) {
        while ((local_8 < 10 && ((unsigned int)(unsigned char)(&DAT_006b4748)[local_8] != 0xfa))) {
            FUN_0044e9c0((unsigned char)(&DAT_006b4748)[local_8] + 0xc9, local_8 * 0x14, param_1, 0x14, 0x14);
            *(unsigned int *)(&DAT_00692f90 + (DAT_0071760c - 1) * 0x40) =
                (unsigned int)(unsigned char)(&DAT_006b4748)[local_8] * 2 + 1;
            *(int *)(&DAT_00692f94 + (DAT_0071760c - 1) * 0x40) =
                *(int *)(&DAT_00692f90 + (DAT_0071760c - 1) * 0x40) - 1;
            if (param_2 != 0) {
                *(unsigned int *)(&DAT_00692fac + (DAT_0071760c - 1) * 0x40) =
                    *(unsigned int *)(&DAT_00692fac + (DAT_0071760c - 1) * 0x40) | 2;
            }
            local_8 = local_8 + 1;
        }
        local_8 = FUN_0044fce0();
        if ((local_8 != 9999) && (200 < *(int *)(&DAT_00692f9c + local_8 * 0x40))) {
            DAT_00695ef4 = *(int *)(&DAT_00692f9c + local_8 * 0x40) - 0xc9;
            DAT_00695f0c = DAT_00695ef4;
            _DAT_006909f8 = local_8;
            SetTimer(DAT_006e932c, 0xc, 500, (TIMERPROC)0x0);
            DAT_00692f64 = *(unsigned int *)(&DAT_00692f74 + local_8 * 0x40);
            DAT_00692f68 = *(unsigned int *)(&DAT_00692f78 + local_8 * 0x40);
            DAT_00717614 = 1;
        }
    }
}
