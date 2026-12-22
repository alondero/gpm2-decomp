// MATCH: exact
// Oracle function at virtual address 0x0040ada0.

extern unsigned short DAT_006ba6e8;
extern unsigned short DAT_006ba6ea;
extern unsigned short DAT_006ba6ec;
extern unsigned short DAT_006ba6ee;
int FUN_004082b0(int param_1, int param_2, int param_3, int param_4, unsigned char param_5);

void FUN_0040ada0(int param_1, int param_2, int param_3, int param_4)
{
    FUN_004082b0(param_1, param_2, param_3 - param_1, param_4 - param_2, 1);
    DAT_006ba6e8 = (short)param_1;
    DAT_006ba6ec = (short)param_3;
    DAT_006ba6ea = (short)param_2;
    DAT_006ba6ee = (short)param_4;
}
