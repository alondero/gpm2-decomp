// MATCH: exact
// Oracle function at virtual address 0x0040ada0.

extern unsigned short DAT_006ba6e8;
extern unsigned short DAT_006ba6ea;
extern unsigned short DAT_006ba6ec;
extern unsigned short DAT_006ba6ee;
int save_or_restore_area(int x, int y, int width, int height, unsigned char flags);

void FUN_0040ada0(int x, int y, int param_3, int param_4)
{
    save_or_restore_area(x, y, param_3 - x, param_4 - y, 1);
    DAT_006ba6e8 = (short)x;
    DAT_006ba6ec = (short)param_3;
    DAT_006ba6ea = (short)y;
    DAT_006ba6ee = (short)param_4;
}
