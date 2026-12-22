// MATCH: exact
// Oracle function at virtual address 0x004aa140.

extern short DAT_006b1cb2;
extern short DAT_006b1fac;
int FUN_004aa1c0(void);
int FUN_0050b100(void);
int FUN_00526e60(void);

void FUN_004aa140(void)
{
    int bVar1;
    int local_c;

    bVar1 = 0;
    for (local_c = 0; local_c < DAT_006b1fac; local_c++) {
        if ((&DAT_006b1cb2)[local_c * 0xd] == 2) {
            bVar1 = 1;
        }
    }
    if (bVar1) {
        FUN_004aa1c0();
    }
    else {
        FUN_0050b100();
        FUN_00526e60();
    }
}
