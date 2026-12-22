// MATCH: exact
// Oracle function at virtual address 0x00428a40.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned int DAT_0069c920;
extern int DAT_0069c994;
extern int DAT_0069c99c;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern unsigned char DAT_0069eee4;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb29;
extern int DAT_006b7414;
extern int DAT_006b7424;
extern unsigned int DAT_006b7568;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006e8b04;
extern int DAT_006e8eec;
extern char DAT_006e9328;
extern int DAT_006f7348;
extern char DAT_00715f3c;
extern char DAT_00715f40;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
unsigned char * FUN_004087b0(int param_1);
int FUN_004290b0(int param_1);
int FUN_00429720(int param_1);
unsigned int FUN_0042b270(unsigned int param_1, unsigned int param_2);
int FUN_0042b350(int param_1);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
char * FUN_00477ad0(char *param_1, char *param_2);
char *FUN_004a6370(int param_1);
char *FUN_004a63f0(int param_1, int param_2);
int sprintf();

void FUN_00428a40(void)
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
        int iVar1;
        char local_194[80];
        unsigned int local_144;
        int local_140;
        int local_13c;
        int local_138;
        char local_134[300];
        unsigned int local_8;
    } f;

    f.local_13c = 0x54;
    f.local_138 = DAT_006e8eec + 0x19;
    DAT_006dd4f8 = 0xb;
    if (DAT_006e9328 == 8) {
        f.local_144 = (unsigned int)(unsigned char)(&DAT_006adb21)[DAT_006b7568 * 0xae];
        f.local_8 = (unsigned int)(unsigned char)(&DAT_006adb22)[DAT_006b7568 * 0xae];
        f.local_140 = FUN_0042b270(f.local_144, f.local_8);
        if (DAT_006e8b04 == 0xe) {
            if (FUN_0042b350(DAT_0069c994) != 0) {
                f.local_13c = f.local_13c + 0x10;
                LoadStringA(DAT_006f7348, 0x3bb2, &DAT_006dace0, 0xff);
                f.slot0 = &DAT_006dace0;
                FUN_004039a0(f.slot0, f.local_138, f.local_13c, 0);
            }
            else {
                f.local_13c = f.local_13c + 0x10;
                LoadStringA(DAT_006f7348, 0x220c, &DAT_006dace0, 0xff);
                f.slot1 = &DAT_006dace0;
                FUN_004039a0(f.slot1, f.local_138, f.local_13c, 0);
            }
            if (DAT_006b7414 != 0) {
                FUN_00477ad0(DAT_0069c920, f.local_194);
                LoadStringA(DAT_006f7348, 0x1feb, &DAT_006dace0, 0xff);
                f.slot2 = &DAT_006dace0;
                sprintf(f.local_134, f.slot2, FUN_004a63f0(&DAT_00715f3c, DAT_006b7414), f.local_194);
                f.local_13c = f.local_13c + 0x10;
                FUN_004039a0(f.local_134, f.local_138, f.local_13c, 0);
                f.local_13c = f.local_13c + 0x10;
                f.local_13c = f.local_13c + 0x10;
                LoadStringA(DAT_006f7348, 0x1fec, &DAT_006dace0, 0xff);
                f.slot3 = &DAT_006dace0;
                FUN_004039a0(f.slot3, f.local_138, f.local_13c, 0);
                if (f.local_140 != 0) {
                    LoadStringA(DAT_006f7348, 0x1fe0, &DAT_006dace0, 0xff);
                    f.slot4 = &DAT_006dace0;
                    sprintf(f.local_134, f.slot4, f.local_194,
                        FUN_004087b0((&DAT_0069eee4)[(DAT_0069c99c + 4 + 0x40000000 - 0x40000000) * 0x34 + f.local_144 * 0xe78]),
                        FUN_004a6370(f.local_140));
                    f.local_13c = f.local_13c + 0x10;
                    FUN_004039a0(f.local_134, f.local_138, f.local_13c, 0);
                }
            }
        }
        else {
            f.iVar1 = FUN_004417d0((int)DAT_006dc7e0, DAT_0069c99c) - 1;
            if (FUN_00429720(DAT_006b7424) == 0) {
                LoadStringA(DAT_006f7348, 0x3b8a, &DAT_006dace0, 0xff);
                f.slot5 = &DAT_006dace0;
                sprintf(f.local_134, f.slot5,
                    FUN_004087b0(DAT_0069c994),
                    &DAT_0069e0f0 +
                    (unsigned int)(unsigned char)(&DAT_0069eb30)
                    [(unsigned int)(unsigned char)(&DAT_006adb21)[DAT_0069c994 * 0xae] * 0xe78]
                    * 0x14,
                    FUN_004087b0(DAT_0069c994));
                FUN_004039a0(f.local_134, f.local_138, f.local_13c, 0);
                f.local_13c = f.local_13c + 0x10;
                return;
                goto join;
            }
            if ((FUN_004290b0(f.iVar1) == 0) || (f.iVar1 < 0)) {
                LoadStringA(DAT_006f7348, 0x1fea, &DAT_006dace0, 0xff);
                f.slot6 = &DAT_006dace0;
                FUN_004039a0(f.slot6, f.local_138, f.local_13c, 0);
            }
            else {
                LoadStringA(DAT_006f7348, 0x2782, &DAT_006dace0, 0xff);
                f.slot7 = &DAT_006dace0;
                sprintf(f.local_134, f.slot7,
                    FUN_004087b0(DAT_0069c994),
                    (unsigned int)(unsigned char)(&DAT_006adb29)[f.iVar1 * 0xae]);
                FUN_004039a0(f.local_134, f.local_138, f.local_13c, 0);
                f.local_13c = f.local_13c + 0x10;
            }
        join:
            f.local_13c = f.local_13c + 0x20;
            if (DAT_006b7414 != 0) {
                LoadStringA(DAT_006f7348, 0x1feb, &DAT_006dace0, 0xff);
                f.slot8 = &DAT_006dace0;
                sprintf(f.local_134, f.slot8, FUN_004a63f0(&DAT_00715f40, DAT_006b7414), DAT_0069c920);
                FUN_004039a0(f.local_134, f.local_138, f.local_13c, 0);
                f.local_13c = f.local_13c + 0x20;
            }
            if (f.local_140 != 0) {
                LoadStringA(DAT_006f7348, 0x1fe0, &DAT_006dace0, 0xff);
                f.slot9 = &DAT_006dace0;
                sprintf(f.local_134, f.slot9, f.local_194,
                    FUN_004087b0((&DAT_0069eee4)[(DAT_0069c99c + 4 + 0x40000000 - 0x40000000) * 0x34 + f.local_144 * 0xe78]),
                    FUN_004a6370(f.local_140));
                f.local_13c = f.local_13c + 0x10;
                FUN_004039a0(f.local_134, f.local_138, f.local_13c, 0);
            }
        }
    }
}
