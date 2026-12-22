// MATCH: exact
// Oracle function at virtual address 0x0042a450.

extern int DAT_006e8eec;
extern int DAT_006f734c;
extern int DAT_00715088;
int FUN_0042a4c0(int param_1, int param_2);
int FUN_0042a680(int param_1);
int FUN_0044af20(int param_1, int param_2, int param_3, int param_4, int param_5);

void FUN_0042a450(void)
{
    int local_8;

    FUN_0044af20(DAT_006e8eec + 0x14, 0x41, DAT_006f734c - 0x28, 0xee, 1);
    for (local_8 = 2; local_8 < DAT_00715088; local_8 = local_8 + 1) {
        FUN_0042a4c0(local_8, 0);
    }
    FUN_0042a680(0);
}
