// MATCH: exact
// Oracle function at virtual address 0x005115b0. Workflow: docs/MATCHING.md

int FUN_004ce400();

int FUN_005115b0(int param_1,int param_2,int param_3)
{
    if (param_3 == 9 || param_3 == 8 || param_3 == 0xa || param_3 == 0x10) {
        return 0;
    } else {
        return FUN_004ce400(param_1,param_2,param_3);
    }
}
