// MATCH: exact
// Oracle function at virtual address 0x004a5140. Workflow: docs/MATCHING.md

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00717610;
int FUN_004a5360();
int FUN_00506c40();

void FUN_004a5140()
{
    int pp;

    if (DAT_0057b2ee != 0 && DAT_0057b2e6 == 0) {
        pp = 0xb;
        FUN_00506c40(0x1d, 0, 0xfe, 0, &pp, 4);
    }
    if (DAT_00717610 != 0) {
        FUN_004a5360();
    }
}
