// MATCH: exact
// Oracle function at virtual address 0x00507f10. Workflow: docs/MATCHING.md

struct rec24 { int x[6]; };
extern int DAT_0055dbb0[];
int FUN_00506c40();

void FUN_00507f10(int param_1, int param_2, int param_3, int param_4)
{
    int pp;

    pp = 0;
    DAT_0055dbb0[0] = param_4;
    *(struct rec24 *)&DAT_0055dbb0[1] = *(struct rec24 *)param_3;
    if ((param_2 & 1) != 0) {
        pp |= 1;
        param_2 &= ~1;
    }
    FUN_00506c40(5, pp, param_1, param_2 | 4, DAT_0055dbb0);
}
