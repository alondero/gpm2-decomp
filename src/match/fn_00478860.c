// MATCH: exact
// Oracle function at virtual address 0x00478860.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern int DAT_0069c998;
extern unsigned char DAT_0069f050;
extern char DAT_0069f05a;
extern char DAT_0069f0c6;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006e8ed0;
extern int DAT_006f7348;
extern unsigned char *PTR_s_Active_Suspension_0071e6f8;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00403d00(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0040bd30(char param_1);
int FUN_00411bf0(unsigned char *param_1);
int FUN_00475ec0(int param_1, int param_2, unsigned char param_3);
int FUN_00476390(int param_1, int param_2);
int sprintf();
int strcpy();

void FUN_00478860(void)
{
    struct {
        char *slot9;
        char *slot8;
        char *slot7;
        char *slot6;
        char *slot5;
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
        int local_e8;
        unsigned int local_e4;
        unsigned int local_e0;
        int local_dc;
        int local_d8;
        int iVar1;
        char local_d0 [200];
        unsigned int local_8;
    } fr;

    FUN_0040bd30(0x14);
    strcpy(fr.local_d0, (&PTR_s_Active_Suspension_0071e6f8)[DAT_0069c998]);
    FUN_00411bf0(fr.local_d0);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x17ed, &DAT_006dace0, 0xff);
    fr.slot0 = &DAT_006dace0;
    fr.local_d8 = FUN_004039a0(fr.slot0, 0x28, 0x32, 4) + 10;
    FUN_004039a0(fr.local_d0, fr.local_d8, 0x32, 6);
    DAT_006dd4f8 = 0xdc;
    if ((&DAT_0069f050)[DAT_006dc7e0 * 0xe78 + DAT_0069c998] == 'd') {
        LoadStringA(DAT_006f7348, 0x26c5, &DAT_006dace0, 0xff);
        fr.slot1 = &DAT_006dace0;
        sprintf(fr.local_d0, fr.slot1);
    }
    else {
        LoadStringA(DAT_006f7348, 0x26c2, &DAT_006dace0, 0xff);
        fr.slot2 = &DAT_006dace0;
        sprintf(fr.local_d0, fr.slot2,
            (unsigned char)(&DAT_0069f050)[DAT_006dc7e0 * 0xe78 + DAT_0069c998] / 10 + 1);
    }
    FUN_004039a0(fr.local_d0, 0x28, 0x52, 0);
    LoadStringA(DAT_006f7348, 0x26c7, &DAT_006dace0, 0xff);
    fr.slot3 = &DAT_006dace0;
    FUN_004039a0(fr.slot3, 0x82, 0xe1, 0);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x26c3, &DAT_006dace0, 0xff);
    fr.slot4 = &DAT_006dace0;
    FUN_004039a0(fr.slot4, 0x82, 0x6e, 0);
    for (fr.local_e8 = 0; fr.local_e8 < 3; fr.local_e8 = fr.local_e8 + 1) {
        FUN_00475ec0(DAT_0069c998, fr.local_e8, 0);
        DAT_006dd4f8 = 0xb;
        LoadStringA(DAT_006f7348, fr.local_e8 + 0x26bf, &DAT_006dace0, 0xff);
        fr.slot5 = &DAT_006dace0;
        FUN_004039a0(fr.slot5, 0x28, fr.local_e8 * 0x14 + 0x82, 0);
        if ((&DAT_0069f050)[DAT_006dc7e0 * 0xe78 + DAT_0069c998] == 'd') {
            LoadStringA(DAT_006f7348, 0x23a5, &DAT_006dace0, 0xff);
            fr.slot6 = &DAT_006dace0;
            FUN_00403d00(fr.slot6, 0xb4, fr.local_e8 * 0x14 + 0x83, 0);
        }
    }
    fr.local_d8 = 0x82;
    fr.local_dc = 0xf2;
    for (fr.local_e8 = 0; fr.local_e8 < 3; fr.local_e8 = fr.local_e8 + 1, fr.local_dc = fr.local_dc + 0x14) {
        fr.local_d8 = 0x82;
        DAT_006dd4f8 = 0xb;
        LoadStringA(DAT_006f7348, fr.local_e8 + 0x26bf, &DAT_006dace0, 0xff);
        fr.slot7 = &DAT_006dace0;
        FUN_004039a0(fr.slot7, 0x28, fr.local_dc + 2, 0);
        fr.local_8 = ((unsigned int *)(&DAT_0069f0c6 + DAT_0069c998 * 0xc + DAT_006dc7e0 * 0xe78))[fr.local_e8];
        fr.iVar1 = ((int *)(&DAT_0069f05a +
            DAT_0069c998 * 0xc + DAT_006dc7e0 * 0xe78))[fr.local_e8];
        if (fr.local_8 == 0) {
            fr.local_e4 = 0;
        }
        else {
            fr.local_e4 = (unsigned int)(fr.iVar1 * 100) / fr.local_8;
        }
        fr.local_e4 = fr.local_e4 >= 100 ? 100 : fr.local_e4;
        if (fr.local_e4 == 0) {
            LoadStringA(DAT_006f7348, 0x26c8, &DAT_006dace0, 0xff);
            fr.slot8 = &DAT_006dace0;
            FUN_004039a0(fr.slot8, 0x82, fr.local_dc + 2, 0);
        }
        else if (fr.local_e4 <= 0) {
            LoadStringA(DAT_006f7348, 0x26c9, &DAT_006dace0, 0xff);
            fr.slot9 = &DAT_006dace0;
            FUN_004039a0(fr.slot9, 0x82, fr.local_dc + 2, 0);
        }
        else {
            fr.local_e4 = fr.local_e4 / 10;
        }
        for (fr.local_e0 = 0; (int)fr.local_e0 < ((int)fr.local_e4 + 0); fr.local_e0 = fr.local_e0 + 1) {
            if ((fr.local_e0 & 1) != 0) {
                FUN_004091c0(fr.local_e8 + 1, fr.local_d8, fr.local_dc, 0x14, 0x14, DAT_006e8ed0);
                fr.local_d8 = fr.local_d8 + 0x14;
            }
            else {
                FUN_004091c0(fr.local_e8 + 4, fr.local_d8, fr.local_dc, 0x14, 0x14, DAT_006e8ed0);
            }
        }
    }
    FUN_00476390(0, 0);
    FUN_00476390(1, 0);
    FUN_00476390(2, 0);
}
