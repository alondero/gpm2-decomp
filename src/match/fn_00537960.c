// MATCH: exact
// Oracle function at virtual address 0x00537960. Workflow: docs/MATCHING.md

extern short DAT_0054ccb0[];
extern short DAT_0054ccc4[];
extern short DAT_0054ccc8[];
extern short DAT_0054ccf0[];
extern short DAT_0054ccf2[];
extern short DAT_0054ccf4[];

void FUN_00537960()
{
    int pp;

    for (pp = 0; pp < 4; pp++) {
        *(unsigned char *)&DAT_0054ccb0[pp * 35] = 0;
        *(int *)&DAT_0054ccc4[pp * 35] = 0;
        *(unsigned char *)&DAT_0054ccc8[pp * 35] = 0;
        *(unsigned char *)&DAT_0054ccf0[pp * 35] = 0;
        DAT_0054ccf2[pp * 35] = 0;
        DAT_0054ccf4[pp * 35] = 0;
    }
}
