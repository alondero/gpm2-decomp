// MATCH: exact
// Oracle function at virtual address 0x0050a340. Workflow: docs/MATCHING.md

extern int DAT_0057b2ee;
void FUN_00506c40();

void FUN_0050a340(int param_1, int param_2, int param_3, int param_4)
{
    int aa[3];

    if (DAT_0057b2ee != 0) {
        aa[0] = param_2;
        aa[1] = param_3;
        aa[2] = param_4;
        FUN_00506c40(0x60, 0, param_1, 0, aa, 0xc);
    }
}
