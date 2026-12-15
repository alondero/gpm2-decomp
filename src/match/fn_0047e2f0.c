// MATCH: exact
// Oracle function at virtual address 0x0047e2f0. Workflow: docs/MATCHING.md

extern int DAT_00713cf0;
int FUN_00403340();
int FUN_00539b88();
int FUN_00539c5a();

void FUN_0047e2f0(void)
{
    int t;
    int *tm;

    FUN_00539b88(&t);
    tm = (int *)FUN_00539c5a(&t);
    if ((tm[4] == 3) && (tm[3] == 1)) {
        FUN_00403340("jackbox2.edy", DAT_00713cf0, 0x6900);
    }
}
