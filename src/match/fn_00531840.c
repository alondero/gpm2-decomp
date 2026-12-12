// MATCH: exact
// Oracle function at virtual address 0x00531840. Workflow: docs/MATCHING.md

extern int DAT_00638ba8;
int FUN_00506c40();
int FUN_00531720();

void FUN_00531840(int param_1,int param_2)
{
    char aa[24];

    aa[0] = param_2;
    FUN_00531720(DAT_00638ba8 + param_2 * 1542,&aa[1]);
    FUN_00506c40(0x1e,0,param_1,0,aa,0x17);
}
