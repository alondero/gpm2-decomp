// MATCH: exact
// Oracle function at virtual address 0x00504470.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#define sprintf sprintf_hidden
#define strcmp strcmp_hidden
#include <windows.h>
#undef memcpy
#undef sprintf
#undef strcmp

extern unsigned char DAT_005498d8;
extern unsigned char DAT_0054cb58;
extern unsigned char DAT_0054ccb0;
extern unsigned char DAT_0054ccc4;
extern unsigned char DAT_0054ccf2;
extern unsigned char DAT_0054ccf4;
extern unsigned int DAT_0054e6c0;
extern unsigned int DAT_0057b2e6;
extern unsigned int DAT_0057b2ea;
extern unsigned int DAT_0057b2ee;
extern unsigned char DAT_00589f00;
extern unsigned char DAT_00589f02;
extern unsigned int DAT_00589fa8;
extern unsigned char DAT_00589fd8;
extern unsigned char DAT_0069c94c;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f98a;
extern unsigned char DAT_006a8a63;
extern unsigned char DAT_006a98db;
extern unsigned char DAT_006aa753;
extern unsigned char DAT_006dd3f0;
extern unsigned char DAT_0071b928;
extern unsigned int DAT_0071c8c4;
extern unsigned int DAT_0071c8cc;
extern unsigned int _DAT_00589fd4;
extern char s__s_SaveGame_Net_0071b92c[];
int FUN_0043c3a0(void);
int FUN_00444910(void);
int FUN_004ac150(int param_1, char *param_2);
int FUN_005068a0(unsigned int param_1, LPCSTR param_2, unsigned char param_3);
int FUN_00507c60(void);
int FUN_005354c0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int memcpy();
int sprintf();
int strcmp();

void FUN_00504470(int param_1)
{
#pragma pack(push, 1)
    struct frame {
        int local_1b8;
        unsigned int local_1b4;
        unsigned char local_4[2];
        unsigned int local_1ae;
        unsigned int local_1aa;
        unsigned int local_1a6;
        unsigned int local_1a2;
        unsigned char local_19e_pad[2];
        unsigned char local_19c;
        unsigned char local_19b [199];
        int local_d4;
        int local_d0;
        char local_cc [200];
    } f;
#pragma pack(pop)

    f.local_1b4 = 0;
    DAT_0057b2ee = 2;
    DAT_0054e6c0 = 2;
    if (DAT_0071c8c4 != 0) {
        DAT_0054cb58 = 0;
        DAT_005498d8 = DAT_0054cb58;
        f.local_d4 = DAT_0071c8cc + 1;
        DAT_0057b2ea = f.local_d4;
        DAT_0057b2e6 = 0;
        for (f.local_d0 = 0; f.local_d0 < 0xe; f.local_d0 = f.local_d0 + 1) {
            (&DAT_0069eb3b)[f.local_d0 * 0xe78] = 0;
        }
        for (f.local_1b4 = 0; (int)f.local_1b4 < f.local_d4 + 0; f.local_1b4 = f.local_1b4 + 1) {
            f.local_d0 = 0;
            goto player_scan_test;
        player_scan_increment:
            f.local_d0 = f.local_d0 + 1;
        player_scan_test:
            if (f.local_d0 < 0xd) {
                if (strcmp(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[f.local_d0 * 0xe78] * 0x14,
                    &DAT_0054ccb0 + f.local_1b4 * 0x46 + 0x18) == 0) {
                }
                else {
                    goto player_scan_increment;
                }
            }
        player_scan_done:
            ;
            *(short *)(&DAT_00589f02 + f.local_1b4 * 0x22) = (short)f.local_1b4;
            (&DAT_00589f00)[f.local_1b4 * 0x22] = 0;
            (&DAT_0069eb3b)[f.local_d0 * 0xe78] = 1;
            if (f.local_1b4 == 0) {
                (&DAT_0069f98a)[f.local_d0 * 0xe78] = DAT_0069c94c;
            }
            else {
                (&DAT_0069f98a)[f.local_d0 * 0xe78] = (&DAT_0054ccf2)[f.local_1b4 * 0x46];
            }
            FUN_00444910();
        }
        for (f.local_1b8 = 1; f.local_1b8 < 4; f.local_1b8 = f.local_1b8 + 1) {
            if (*(int *)((int)&DAT_0054ccc4 + f.local_1b8 * 0x46) != 0) {
                (&DAT_0069f98a)[*(short *)(&DAT_0054ccf4 + f.local_1b8 * 0x46) * 0xe78] =
                    (&DAT_0054ccf2)[f.local_1b8 * 0x46];
            }
        }
        DAT_006aa753 = 2;
        DAT_006a98db = 2;
        DAT_006a8a63 = 2;
        DAT_00589f00 = 1;
        f.local_1b4 = 1;
        goto send_test;
    send_increment:
        f.local_1b4 = f.local_1b4 + 1;
    send_test:
        if ((f.local_d4 + 0) > (int)f.local_1b4) {
            f.local_4[0] = 0x1f;
            f.local_4[1] = 0;
            f.local_1ae = 0x16;
            f.local_1aa = 0;
            f.local_1a6 = 0;
            f.local_1a2 = f.local_d4 << 8 | f.local_1b4;
            f.local_19c = (unsigned char)f.local_1b4;
            memcpy(f.local_19b, &f.local_4[0], 0x12);
            FUN_005354c0(f.local_1b4, &f.local_19c, 0x13);
            goto send_increment;
        }
    send_done:
        ;
        FUN_0043c3a0();
        if (param_1 == 2) {
            FUN_004ac150(8, &DAT_0071b928);
        }
        DAT_00589fa8 = 1;
        DAT_00589fd8 = 0;
        _DAT_00589fd4 = 1;
        sprintf(f.local_cc, s__s_SaveGame_Net_0071b92c, &DAT_006dd3f0);
        FUN_004ac150(1, f.local_cc);
        FUN_005068a0(0xfb, f.local_cc, 0x62);
        FUN_00507c60();
        DAT_00589fa8 = 0;
    }
}
