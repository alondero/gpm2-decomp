// MATCH: exact
// Oracle function at virtual address 0x00535fb0. Workflow: docs/MATCHING.md

extern char DAT_0054ccb0[];
extern char DAT_0071c810[];
int strcmp();

int FUN_00535fb0(int param_1)
{
    int pp;

    for (pp = 0; pp < 0xd; pp++) {
        if (strcmp((char *)&((short *)DAT_0054ccb0)[param_1 * 35] + 0x18,&DAT_0071c810[pp * 10]) == 0) {
            return pp;
        }
    }
    return 0;
}
