// MATCH: exact
// Oracle function at virtual address 0x004cf8e0.

extern char DAT_004cfb80[];
extern char DAT_004cfe70[];
extern unsigned char DAT_005ca094;
extern char DAT_005ca180[];
extern char DAT_005ca188[];
extern char DAT_0069d24c[];
extern char DAT_0069eee4[];
extern char DAT_0069ef18[];
extern char DAT_0069ef4c[];
extern char DAT_0069ef80[];
extern char DAT_006ac4ec[];
extern char DAT_006ad15c[];
extern char DAT_006adb29[];
extern char DAT_006b3d3c[];
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern int DAT_006f7348;
extern int FUN_00405b30();
extern int FUN_00405c90();
extern int FUN_00406770();
extern int FUN_00441650();
extern int FUN_004416b0();
extern int FUN_00441710();
extern int FUN_00441770();
extern int FUN_004417d0();
extern int FUN_004c3df0();
extern int FUN_004cf3d0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_004cf8e0(void)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (*(unsigned char *)(DAT_005ca180 + DAT_005ca094 * 0x2c)) {
    case 0xd:
        if (*(unsigned char *)(DAT_006b3d3c + FUN_00441650(DAT_006dc7e0) * 0x4c) == 1 && *(unsigned char *)(DAT_0069eee4 + DAT_006dc7e0 * 0xe78) != 0x20) {
            FUN_004cf3d0();
        }
        return;
    case 0xe:
        if (*(unsigned char *)(DAT_006ac4ec + FUN_004416b0(DAT_006dc7e0) * 0x4c) == 1 && *(unsigned char *)(DAT_0069ef18 + DAT_006dc7e0 * 0xe78) != 0x20) {
            FUN_004cf3d0();
        }
        return;
    case 0xf:
        if (*(unsigned char *)(DAT_006ad15c + FUN_00441710(DAT_006dc7e0) * 0x4c) == 1 && *(unsigned char *)(DAT_0069ef4c + DAT_006dc7e0 * 0xe78) != 0x20) {
            FUN_004cf3d0();
        }
        return;
    case 0x10:
        if (*(unsigned char *)(DAT_0069d24c + FUN_00441770(DAT_006dc7e0) * 0x4e) == 1 && *(unsigned char *)(DAT_0069ef80 + DAT_006dc7e0 * 0xe78) != 0x20) {
            FUN_004cf3d0();
        }
        return;
    case 0x11:
        _f.local_4 = *(int *)(DAT_005ca188 + DAT_005ca094 * 0x2c);
        if (*(unsigned char *)(DAT_006adb29 + (FUN_004417d0(DAT_006dc7e0, _f.local_4) - 1) * 0xae) == 0) {
            LoadStringA(DAT_006f7348, 0x1b6c, (int)DAT_006dace0, 0xff);
            _f.local_8 = (int)DAT_006dace0;
            FUN_00405b30(_f.local_8, 0x1e0, 0x100, 0, (int)DAT_004cfb80, (int)DAT_004cfe70);
            FUN_00405c90(0x10);
            FUN_00406770(0);
        }
        else {
            FUN_004c3df0();
        }
        return;
    }
}
