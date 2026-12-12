// MATCH: exact
// Oracle function at virtual address 0x0050a690. Workflow: docs/MATCHING.md

extern int DAT_0057b2ee;
extern unsigned char DAT_0066dc37;
int FUN_005025b0();
int FUN_00502670();
int FUN_00506b90();
int FUN_00507e90();

void __stdcall FUN_0050a690(int param_1, int param_2, int param_3, int param_4)
{
    int aa[6];

    if (DAT_0057b2ee != 0) {
        if (DAT_0066dc37 != 0) {
            aa[4] = 0x75;
            FUN_00506b90(0xfe, 0, aa, FUN_00502670);
        } else {
            FUN_00507e90();
            FUN_005025b0();
        }
    }
}
