// MATCH: exact
// Oracle function at virtual address 0x0052b4d0. Workflow: docs/MATCHING.md

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern short DAT_00645d00;
extern int DAT_0069c994;
void FUN_0044ead0();
void FUN_00509e50();
int FUN_00506c40();

void FUN_0052b4d0(int param_1)
{
    int aa[3];

    DAT_0069c994 = param_1;
    if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
        DAT_00645d00 = DAT_0069c994;
        FUN_00509e50(0x7f02);
        aa[0] = 7;
        aa[1] = 0xb;
        aa[2] = (unsigned char)DAT_00645d00;
        FUN_00506c40(0x1d,0,0xfc,0,aa,0xc);
    } else {
        FUN_0044ead0(0);
    }
}
