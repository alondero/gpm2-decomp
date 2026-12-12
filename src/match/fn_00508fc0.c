// MATCH: exact
// Oracle function at virtual address 0x00508fc0. Workflow: docs/MATCHING.md

extern int DAT_0057b2ee;
extern char DAT_0057b4a0[];
int memcpy();
int FUN_00509060();
int FUN_00506c40();

void FUN_00508fc0(int param_1,int param_2,int param_3,int param_4)
{
    if (DAT_0057b2ee == 0x63 || DAT_0057b2ee == 1) {
        DAT_0057b4a0[0] = param_1;
        memcpy(&DAT_0057b4a0[1],param_2,param_3);
        if (param_4 != 0) {
            FUN_00509060(6,param_3 + 1);
        } else {
            FUN_00509060(5,param_3 + 1);
        }
    } else {
        FUN_00506c40(param_1,0,0xfe,0,param_2,param_3);
    }
}
