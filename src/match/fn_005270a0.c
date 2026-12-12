// MATCH: exact
// Oracle function at virtual address 0x005270a0. Workflow: docs/MATCHING.md

extern int DAT_0057b2ee;
extern short DAT_00645d02;
extern unsigned char DAT_0066dc37;
void FUN_004f55b0();
void FUN_004f8c20();
void FUN_00533b50();

void FUN_005270a0()
{
    if (DAT_0066dc37 != 0) {
        FUN_004f8c20();
        FUN_004f55b0();
        if (DAT_0057b2ee != 0) {
            if (DAT_00645d02 != 5) {
                FUN_00533b50();
            }
        }
    }
}
