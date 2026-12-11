// MATCH: exact
// Oracle function at virtual address 0x005040a0. Workflow: docs/MATCHING.md

extern int DAT_00589fd0;
extern int DAT_00589fc0;
void FUN_00506b60();

void FUN_005040a0(int param_1)
{
    int aa[6];

    DAT_00589fd0 = 1;
    DAT_00589fc0 = param_1;
    aa[4] = 0x19;
    FUN_00506b60(0xfe, 0, aa);
}
