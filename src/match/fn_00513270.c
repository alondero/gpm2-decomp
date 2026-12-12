// MATCH: exact
// Oracle function at virtual address 0x00513270. Workflow: docs/MATCHING.md

extern int DAT_0057b2e6;
extern int DAT_0057b2ea[];
extern int DAT_0057b2ee;
extern int DAT_00718758;
int FUN_0051bd00();
void FUN_00513300();
void FUN_005131c0();

void FUN_00513270()
{
    int pp;

    if (DAT_0057b2ee != 0) {
        if (DAT_0057b2e6 == 0) {
            DAT_00718758 = 1;
            for (pp = 0; DAT_0057b2ea[0] > pp; pp++) {
                FUN_00513300(pp,FUN_0051bd00(pp),1);
            }
            DAT_00718758 = 0;
        }
    } else {
        FUN_005131c0(0,0,1);
    }
}
