// MATCH: exact
// Oracle function at virtual address 0x00536d70.

extern char DAT_0054ccb0[];
extern char DAT_0054ccc8[];
extern char DAT_0054ccc4[];

void FUN_00536d70()
{
    int i;

    for (i = 0; i < 4; i++) {
        DAT_0054ccb0[i * 70] = 0;
        *(int *)&DAT_0054ccc4[i * 70] = 0;
        DAT_0054ccc8[i * 70] = 0;
    }
}
