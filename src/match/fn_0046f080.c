// MATCH: exact
// Oracle function at virtual address 0x0046f080. Workflow: docs/MATCHING.md

extern int DAT_0057b2ee;
extern char DAT_006b4796[];
extern char DAT_006b4798[];
int FUN_00506c40();

void FUN_0046f080(int param_1,int param_2)
{
    char aa[4];

    if (DAT_0057b2ee != 0) {
        aa[0] = param_1;
        aa[1] = param_2;
        aa[2] = *(&DAT_006b4796[param_1 * 432] + param_2 * 144);
        aa[3] = *(&DAT_006b4798[param_1 * 432] + param_2 * 144);
        FUN_00506c40(0x6a,0,0xfe,0,aa,4);
    }
}
