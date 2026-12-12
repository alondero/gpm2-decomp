// MATCH: exact
// Oracle function at virtual address 0x0046f100. Workflow: docs/MATCHING.md

extern int DAT_0057b2ee;
extern char DAT_006b479a[];
int FUN_00506c40();

void FUN_0046f100(int param_1, int param_2)
{
    int aa[3];

    if (DAT_0057b2ee != 0) {
        aa[0] = param_1;
        aa[1] = param_2;
        aa[2] = *(short *)(&DAT_006b479a[param_1 * 432] + param_2 * 144);
        FUN_00506c40(0x6c, 0, 0xfe, 0, aa, 0xc);
    }
}
