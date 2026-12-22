// MATCH: exact
// Oracle function at virtual address 0x004875a0.

extern unsigned int DAT_00638cf4;
int FUN_004875c0(void);

void FUN_004875a0(void)
{
    if (DAT_00638cf4 != 0) {
        FUN_004875c0();
    }
}
