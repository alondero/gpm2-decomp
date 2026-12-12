// MATCH: exact
// Oracle function at virtual address 0x00504890. Workflow: docs/MATCHING.md

extern int DAT_0057b2ee;
extern char DAT_006b3d28;
int FUN_00506c40();

void FUN_00504890(int param_1,int param_2,int param_3,int param_4)
{
    char aa[4];

    DAT_006b3d28 = 1;
    if (DAT_0057b2ee != 0) {
        aa[0] = param_1;
        aa[1] = param_2;
        aa[2] = param_3;
        aa[3] = param_4;
        FUN_00506c40(0x50,0,0xfe,0,aa,4);
    }
}
