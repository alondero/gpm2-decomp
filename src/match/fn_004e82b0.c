// MATCH: exact
// Oracle function at virtual address 0x004e82b0.

extern unsigned char DAT_005b7980;
int FUN_004e59b0(unsigned int param_1, unsigned int param_2, unsigned int param_3);

void FUN_004e82b0(void)
{
    int local_8;

    FUN_004e59b0(4, 4, 1);
    for (local_8 = 0; local_8 < 0x36; local_8 = local_8 + 1) {
        if (local_8 != 0x22) {
            FUN_004e59b0(local_8, 4, 1);
        }
    }
    FUN_004e59b0(10, 0x2b, 1);
    DAT_005b7980 = 10;
}
