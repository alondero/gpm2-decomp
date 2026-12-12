// MATCH: exact
// Oracle function at virtual address 0x00527040. Workflow: docs/MATCHING.md

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern short DAT_00645d02;
extern unsigned char DAT_0066dc37;
void FUN_004f5540();
void FUN_004f8bf0();
void FUN_00507e90();
void FUN_00533ba0();

void FUN_00527040()
{
    if (DAT_0066dc37 != 0) {
        FUN_004f8bf0();
        FUN_004f5540();
        FUN_00507e90();
        if (DAT_0057b2ee != 0) {
            if (DAT_00645d02 != 5) {
                FUN_00533ba0(DAT_0057b2e6);
            }
        }
    }
}
