// MATCH: exact
// Oracle function at virtual address 0x004e5950. Workflow: docs/MATCHING.md

extern int DAT_0057b2ee;
int FUN_004e59b0();
int FUN_00506c40();

void FUN_004e5950(int param_1, int param_2, int param_3)
{
    int aa[3];

    FUN_004e59b0(param_1, param_2, param_3);
    if (DAT_0057b2ee != 0) {
        aa[0] = param_1;
        aa[1] = param_2;
        aa[2] = param_3;
        FUN_00506c40(0x51, 0, 0xfe, 0, aa, 0xc);
    }
}
