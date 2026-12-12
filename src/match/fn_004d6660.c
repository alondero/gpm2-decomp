// MATCH: exact
// Oracle function at virtual address 0x004d6660. Workflow: docs/MATCHING.md

extern int DAT_0057b2e6;
extern int DAT_00715078;
int FUN_004d66d0();
int FUN_00506c40();

void FUN_004d6660()
{
    int aa[3];

    if (DAT_0057b2e6 == 0) {
        FUN_004d66d0(DAT_0057b2e6, DAT_00715078);
    } else {
        aa[0] = 3;
        aa[1] = DAT_0057b2e6;
        aa[2] = DAT_00715078;
        FUN_00506c40(0xfc, 0, 0xfc, 0, aa, 0xc);
    }
}
