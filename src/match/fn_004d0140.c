// MATCH: exact
// Oracle function at virtual address 0x004d0140.

extern unsigned char DAT_006adb1e;
extern unsigned char DAT_006b47fa;
extern unsigned char DAT_006b4808;
extern short DAT_006dc7e0;
int FUN_004c3df0(void);
int FUN_004d0300(void);
int FUN_00507e90(void);

void FUN_004d0140(void)
{
    int local_c;
    int local_8;

    local_c = -1;
    for (local_8 = 0; local_8 < 3; local_8 = local_8 + 1) {
        if ((*(short *)(&DAT_006b47fa + local_8 * 0x90 + DAT_006dc7e0 * 0x1b0) <
            (short)(unsigned short)DAT_006adb1e) ||
            ((&DAT_006b4808)[local_8 * 0x90 + DAT_006dc7e0 * 0x1b0] == 0)) {
            local_c = local_8;
        }
    }
    FUN_00507e90();
    if (local_c != -1) {
        FUN_004d0300();
    }
    else {
        FUN_004c3df0();
    }
}
