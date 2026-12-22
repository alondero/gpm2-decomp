// MATCH: exact
// Oracle function at virtual address 0x004a1eb0.

extern short DAT_00638cf0;
extern short DAT_00645d00;
extern char DAT_00647457;
extern short DAT_0067db2c;
int FUN_00482840(unsigned int param_1, unsigned int param_2);
int FUN_004a1f20(int param_1, int param_2);
int FUN_004ab510(int param_1, unsigned int param_2);
int FUN_0050bbd0(unsigned int param_1, int param_2);

void FUN_004a1eb0(void)
{
    DAT_00638cf0 = FUN_004ab510((int)DAT_00638cf0, 1);
    DAT_0067db2c = FUN_0050bbd0((int)DAT_00638cf0, 0);
    DAT_00645d00 = FUN_004a1f20((int)DAT_0067db2c, (int)DAT_00638cf0);
    DAT_00647457 = 0;
    FUN_00482840(0xffff, 1);
}
