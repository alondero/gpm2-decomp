// MATCH: exact
// Oracle function at virtual address 0x004fa5e0.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define memcpy memcpy_hidden
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef atoi
#undef memcpy
#undef rand
#undef sprintf

extern int DAT_00589fdc;
extern int DAT_00589fe0;
extern int DAT_0058a5f8;
extern int DAT_0058a5fc;
extern int DAT_0058a600;
extern int DAT_00638ba8;
extern short DAT_00645d02;
extern char DAT_00690a10;
extern char DAT_00692f7c;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_0069ec0d;
extern char DAT_0069f966;
extern unsigned char DAT_006ba644;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00713cf0;
extern int DAT_00717610;
extern char DAT_0071b5f8;
extern char DAT_0071b5fc;
extern int _DAT_00589fe4;
int FUN_00407790(int a1, int a2);
int FUN_00414540(int param_1);
int FUN_00448b50(int param_1, unsigned char param_2, unsigned int param_3);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0044ead0(int a1);
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_00465780(int param_1);
int FUN_0046a170(void);
int FUN_004f9db0(int param_1);
int FUN_004faa90(void);
int FUN_004fae40(void);
int FUN_004faf00(void);
int FUN_004faff0();
int FUN_004fb070();
int FUN_004fb610();
int FUN_004fbcc0(void);
int atoi();
int memcpy();
int rand();
int sprintf();

void FUN_004fa5e0(void)
{
    int ff;
    int ss;
    struct {
        int iVar3;
        int sVar1;
        unsigned int uVar2;
    } s;

    DAT_00645d02 = 7;
    if ((DAT_00717610 >= 1) && (DAT_00717610 <= 4)) {
        DAT_0069c994 = DAT_0058a600;
        DAT_0069c998 = DAT_0058a5fc;
        DAT_0069c99c = DAT_0058a5f8;
    }
    switch(DAT_00717610) {
    case 0:
        break;
    case 4:
        DAT_00589fdc = 1;
        FUN_0046a170();
        break;
    case 5:
        DAT_0069c998 = DAT_0058a5fc;
        (&DAT_0069ec0d)[DAT_006dc7e0 * 0xe78] = (char)atoi(&DAT_00690a10 + 0x1c2);
        FUN_00465780(4);
        break;
    case 6:
        (&DAT_0069ec0d)[DAT_006dc7e0 * 0xe78] = (char)atoi(&DAT_00690a10 + 0x1c2);
        FUN_004fb610();
        break;
    case 7:
        (&DAT_0069ec0d)[DAT_006dc7e0 * 0xe78] = (char)atoi(&DAT_00690a10 + 0x1c2);
        if (*(short *)(&DAT_0069f966 + DAT_006dc7e0 * 0xe78) < 0xc) {
            FUN_004fbcc0();
        }
        else {
            LoadStringA(DAT_006f7348, 0x2733, &DAT_006e8a00, 0xff);
            ff = (int)&DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x2732, &DAT_006dace0, 0xff);
            ss = (int)&DAT_006dace0;
            FUN_0044d760(DAT_006e932c, ss, ff, 0);
        }
        break;
    case 8:
        s.iVar3 = FUN_004f9db0(DAT_0058a5fc);
        if ((s.iVar3 + 0) != DAT_0058a5fc) {
            _DAT_00589fe4 = (int)*(short *)(DAT_0058a5f8 * 0x606 + 0x22 + DAT_00638ba8);
            DAT_0058a5fc = s.iVar3;
            DAT_0058a5f8 = DAT_006dc7e0 * 3 + s.iVar3;
            if (DAT_006ba644 != 0) {
                DAT_00589fe0 = 0;
                s.sVar1 = *(short *)(DAT_0058a5f8 * 0x606 + 0x22 + DAT_00638ba8);
                memcpy((void *)((int)DAT_00713cf0 + 0x1000), DAT_00713cf0, 0x1000);
                FUN_00414540((int)s.sVar1);
                s.sVar1 = (rand() * 3) / 0x7fff;
                switch (s.sVar1) {
                case 1:
                    FUN_00407790((void *)FUN_004faf00, 10);
                    break;
                case 2:
                    FUN_00407790((void *)FUN_004fae40, 10);
                    break;
                default:
                    FUN_00407790((void *)FUN_004faa90, 10);
                    break;
                }
            }
            else {
                FUN_0044ead0(0);
            }
        }
        break;
    case 9:
        s.uVar2 = atoi(&DAT_00690a10 + 0x1c2);
        break;
    case 10:
        s.uVar2 = atoi(&DAT_00690a10 + 0x1c2);
        sprintf(&DAT_00690a10 + 0x1c2, &DAT_0071b5f8, s.uVar2 + 1);
        FUN_0044eb90(9, 0);
        break;
    case 0xb:
        s.uVar2 = atoi(&DAT_00690a10 + 0x1c2);
        if (1 < (int)s.uVar2) {
            sprintf(&DAT_00690a10 + 0x1c2, &DAT_0071b5fc, s.uVar2 - 1);
            FUN_0044eb90(9, 0);
        }
        break;
    case 0xc:
        s.sVar1 = *(unsigned int *)(&DAT_00692f7c + DAT_00717610 * 0x40);
        *(unsigned int *)(&DAT_00692f7c + DAT_00717610 * 0x40) = 0x104;
        FUN_00448b50(DAT_00717610, 0x15, (void *)FUN_004fb070);
        *(unsigned int *)(&DAT_00692f7c + DAT_00717610 * 0x40) = s.sVar1;
        break;
    case 0xd:
        s.sVar1 = *(unsigned int *)(&DAT_00692f7c + DAT_00717610 * 0x40);
        *(unsigned int *)(&DAT_00692f7c + DAT_00717610 * 0x40) = 0x104;
        FUN_00448b50(DAT_00717610, 0x14, (void *)FUN_004faff0);
        *(unsigned int *)(&DAT_00692f7c + DAT_00717610 * 0x40) = s.sVar1;
        break;
    }
}
