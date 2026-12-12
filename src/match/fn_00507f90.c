// MATCH: exact
// Oracle function at virtual address 0x00507f90. Workflow: docs/MATCHING.md

extern int DAT_005498b4;
extern int DAT_0057b2ee;
int FUN_00509e50();
int FUN_00537790();

void FUN_00507f90(int param_1)
{
    int pp;

    if (DAT_0057b2ee == 0x63 || DAT_0057b2ee == 1) {
        pp = FUN_00509e50(0x7f02);
        DAT_005498b4 = 1;
        FUN_00537790(param_1);
        DAT_005498b4 = 0;
        FUN_00509e50(pp & 0xffff);
    }
}
