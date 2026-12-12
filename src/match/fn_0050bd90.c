// MATCH: exact
// Oracle function at virtual address 0x0050bd90. Workflow: docs/MATCHING.md

extern int DAT_0057b2e6;
extern int DAT_0057b2ea[];
extern int DAT_0057b2ee;
extern short DAT_00638cf0;
extern unsigned char DAT_00645d00;
extern unsigned char DAT_00646057[];
extern short DAT_006dc7e0;
void FUN_0050be40();

void FUN_0050bd90()
{
    int pp;

    if (DAT_0057b2ee != 0 && DAT_0057b2e6 == 0) {
        for (pp = 0; DAT_0057b2ea[0] > pp; pp++) {
            FUN_0050be40(pp);
            DAT_00646057[pp] = DAT_00645d00;
        }
        DAT_00638cf0 = DAT_0057b2e6;
        FUN_0050be40(DAT_00638cf0);
    } else {
        DAT_00638cf0 = DAT_006dc7e0;
        FUN_0050be40(DAT_006dc7e0);
    }
}
