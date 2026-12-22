// MATCH: exact
// Oracle function at virtual address 0x004e4b90.

extern char DAT_0069e0f0[];
extern char DAT_0069eb30[];
extern char DAT_006adb21[];
extern char DAT_006adb88[];
extern char DAT_0071aad0[];
extern char DAT_0071ab18[];
extern char DAT_0071ab70[];
extern int FUN_004087b0();
extern int FUN_004417d0();
extern int fclose();
extern int fopen();
extern int fprintf();

void FUN_004e4b90(void)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_c = 0;
    _f.local_8 = fopen("stats.txt", (int)DAT_0071aad0);
    fprintf(_f.local_8, "DRIVERS\r\n");
    for (_f.local_c = 0; _f.local_c < 0x4e; _f.local_c++) {
        if (*(unsigned char *)(DAT_006adb21 + _f.local_c * 0xae) >= 0xe) {
            fprintf(_f.local_8, "%.2d %20s  %20s (%.2d)    %.2d  \r\n", _f.local_c, FUN_004087b0(_f.local_c), "No team", *(unsigned char *)(DAT_006adb21 + _f.local_c * 0xae), *(unsigned char *)(DAT_006adb88 + _f.local_c * 0xae));
        }
        else {
            fprintf(_f.local_8, (int)DAT_0071ab18, _f.local_c, FUN_004087b0(_f.local_c), (int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + *(unsigned char *)(DAT_006adb21 + _f.local_c * 0xae) * 0xe78) * 0x14), *(unsigned char *)(DAT_006adb21 + _f.local_c * 0xae), *(unsigned char *)(DAT_006adb88 + _f.local_c * 0xae));
        }
    }
    fprintf(_f.local_8, "CARS IN RACE\r\n");
    for (_f.local_c = 0; _f.local_c < 0x2a; _f.local_c++) {
        _f.local_4 = FUN_004417d0(_f.local_c / 3, _f.local_c % 3) - 1;
        if (_f.local_4 >= 0) {
            fprintf(_f.local_8, "%.2d %20s  %20s (%.2d)\r\n", _f.local_c, FUN_004087b0(_f.local_4), (int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + *(unsigned char *)(DAT_006adb21 + _f.local_4 * 0xae) * 0xe78) * 0x14), *(unsigned char *)(DAT_006adb21 + _f.local_4 * 0xae));
        }
        else {
            fprintf(_f.local_8, (int)DAT_0071ab70, _f.local_c, "No One", (int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + *(unsigned char *)(DAT_006adb21 + _f.local_4 * 0xae) * 0xe78) * 0x14), *(unsigned char *)(DAT_006adb21 + _f.local_4 * 0xae));
        }
    }
    fclose(_f.local_8);
}
