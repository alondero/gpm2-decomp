// MATCH: exact
// Oracle function at virtual address 0x0040ee70.

extern unsigned char DAT_006dd4f8;
int FUN_0040eec0(int param_1, int param_2);

void FUN_0040ee70(void)
{
    int local_8;

    DAT_006dd4f8 = 0xb;
    for (local_8 = 0; local_8 < 0x2a; local_8 = local_8 + 1) {
        FUN_0040eec0(local_8, 0);
    }
    DAT_006dd4f8 = 10;
}
