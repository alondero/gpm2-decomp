// MATCH: exact
// Oracle function at virtual address 0x00479430.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0067dc20;
extern unsigned char DAT_0067dc21;
extern unsigned char DAT_0067dc22;
extern unsigned char DAT_0067dc23;
extern unsigned char DAT_0067dc24;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_0069ed20;
extern unsigned char DAT_006b2e42;
extern unsigned char DAT_006b2e46;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern int DAT_006f7348;
extern unsigned int DAT_00715078;
extern unsigned char DAT_00717f90;
extern unsigned char DAT_00717fe8;
extern unsigned char DAT_00718040;
extern unsigned char DAT_00718098;
extern unsigned char DAT_007180f0;
extern unsigned char DAT_007184a8;
extern unsigned char DAT_007184ac;
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0044e0e0(int a1, int a2, int a3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(int a1);
int FUN_004508b0();
int FUN_00479850(void);
int FUN_004799b0(void);
int FUN_00479e70(void);
unsigned int FUN_0047e350(int param_1, unsigned int param_2);
int FUN_004e06a0(int param_1);

void FUN_00479430(int param_1)
{
    struct frame {
        char *slot3;
        char *cache3;
        char *slot2;
        char *cache2;
        char *slot1;
        char *cache1;
        char *slot0;
        char *cache0;
        int iVar2;
        unsigned int local_18;
        int local_y;
        int local_10;
        int local_x;
        unsigned int uVar1;
    } f;

    f.local_18 = 0;
    f.local_10 = 0;
    if (param_1 == 0) {
        LoadStringA(DAT_006f7348, 0x18bb, &DAT_006e8a00, 0xff);
        f.cache0 = &DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x3b15, &DAT_006dace0, 0xff);
        f.slot0 = &DAT_006dace0;
        FUN_0044d760(DAT_006e932c, f.slot0, f.cache0, 0);
    }
    else {
        DAT_0067dc24 = 0;
        DAT_0067dc23 = DAT_0067dc24;
        DAT_0067dc22 = DAT_0067dc23;
        DAT_0067dc21 = DAT_0067dc22;
        DAT_0067dc20 = DAT_0067dc21;
        for (; (int)f.local_18 < 0x1a; f.local_18 = f.local_18 + 1) {
            if (FUN_0047e350((int)DAT_006dc7e0, f.local_18, 0x10) == 1) {
                f.iVar2 = *(int *)(&DAT_006b2e42 + f.local_18 * 0x1a);
                f.uVar1 = *(unsigned int *)(&DAT_006b2e46 + f.local_18 * 0x1a);
                if (f.uVar1 <= (unsigned int)(f.iVar2 * 2)) {
                    DAT_0067dc20 = 1;
                    f.local_18 = 0x1a;
                }
                if (f.uVar1 <= (unsigned int)(f.iVar2 * 5)) {
                    DAT_0067dc21 = 1;
                }
                if (f.uVar1 <= (unsigned int)(f.iVar2 * 100) / 0xf) {
                    DAT_0067dc22 = 1;
                }
                if (f.uVar1 <= (unsigned int)(f.iVar2 * 10)) {
                    DAT_0067dc23 = 1;
                }
                if (f.uVar1 <= (unsigned int)(f.iVar2 * 0x14)) {
                    DAT_0067dc24 = 1;
                }
            }
        }
        DAT_0069c998 = 0;
        FUN_0044e0e0((void *)FUN_004799b0, (void *)FUN_00479e70, (void *)FUN_00479850);
        FUN_0044e240(99, &DAT_007184a8, 0x23a, 0x199, 0, 0x400d, 0, 1, 0);
        for (f.local_18 = 0; f.local_18 < 0x16; f.local_18 = f.local_18 + 1) {
            if (((&DAT_0067dc20)[*(int *)(&DAT_007180f0 + f.local_18 * 4)] == 1) &&
                ((&DAT_0069ed20)[DAT_006dc7e0 * 0xe78 + f.local_18] == 0xff)) {
                f.local_x = (*(int *)(&DAT_00718040 + f.local_18 * 4) >> 1) +
                    *(int *)(&DAT_00717f90 + f.local_18 * 4) - 10;
                f.local_y = (*(int *)(&DAT_00718098 + f.local_18 * 4) >> 1) +
                    *(int *)(&DAT_00717fe8 + f.local_18 * 4) - 10;
                FUN_0044e240(f.local_18 + 0x14, &DAT_007184ac, f.local_x, f.local_y, 1, 0, 0, f.local_18 * 2 + 0x5d, 0x8000);
                f.local_10 = f.local_10 + 1;
            }
        }
        FUN_004508b0();
        FUN_0044ead0(0);
        if (DAT_0067dc24 == 0) {
            LoadStringA(DAT_006f7348, 0x1ef1, &DAT_006e8a00, 0xff);
            f.cache1 = &DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x1fa9, &DAT_006dace0, 0xff);
            f.slot1 = &DAT_006dace0;
            FUN_0044d760(DAT_006e932c, f.slot1, f.cache1, 0);
        }
        else if (f.local_10 == 0) {
            LoadStringA(DAT_006f7348, 0x1ef1, &DAT_006e8a00, 0xff);
            f.cache2 = &DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x2390, &DAT_006dace0, 0xff);
            f.slot2 = &DAT_006dace0;
            FUN_0044d760(DAT_006e932c, f.slot2, f.cache2, 0);
        }
        else {
            LoadStringA(DAT_006f7348, 0x1ef1, &DAT_006e8a00, 0xff);
            f.cache3 = &DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x1faa, &DAT_006dace0, 0xff);
            f.slot3 = &DAT_006dace0;
            FUN_0044d760(DAT_006e932c, f.slot3, f.cache3, 0);
        }
        FUN_004e06a0(0x22);
        DAT_00715078 = 0;
    }
}
