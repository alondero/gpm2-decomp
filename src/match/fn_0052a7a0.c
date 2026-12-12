// MATCH: exact
// Oracle function at virtual address 0x0052a7a0. Workflow: docs/MATCHING.md

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern short DAT_0067d9d6;
extern int DAT_00717610;
int FUN_00506c40();
void FUN_00519760();
void FUN_0052bcb0();

void FUN_0052a7a0()
{
    int aa[2];

    if (DAT_00717610 != 0) {
        if (DAT_0057b2ee != 0) {
            aa[0] = 6;
            aa[1] = 0;
            FUN_00506c40(0x1d,0,0xfe,0,aa,8);
        }
        if (DAT_0067d9d6 != 0) {
            if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
                DAT_0067d9d6 = 0;
            }
            FUN_0052bcb0();
        } else {
            FUN_00519760();
        }
    }
}
