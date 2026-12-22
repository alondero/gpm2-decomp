// MATCH: exact
// Oracle function at virtual address 0x0040adf0.

extern short DAT_006ba6e8;
extern short DAT_006ba6ea;
extern short DAT_006ba6ec;
extern short DAT_006ba6ee;
int FUN_004082b0(int param_1, int param_2, int param_3, int param_4, unsigned char param_5);

void FUN_0040adf0(void)
{
    if (DAT_006ba6e8 >= 0) {
        FUN_004082b0((int)DAT_006ba6e8, (int)DAT_006ba6ea, (int)DAT_006ba6ec - (int)DAT_006ba6e8,
            (int)DAT_006ba6ee - (int)DAT_006ba6ea, 2);
    }
}
