// MATCH: exact
// Oracle function at virtual address 0x004aae50.

extern unsigned int DAT_00717610;
int FUN_004aae80(void);
int FUN_0050b100(void);
int FUN_00526e60(void);

void FUN_004aae50(void)
{
    if (DAT_00717610 != 0) {
        FUN_004aae80();
        FUN_00526e60();
        FUN_0050b100();
    }
}
