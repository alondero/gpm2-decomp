// MATCH: exact
// Oracle function at virtual address 0x0052bcb0. Workflow: docs/MATCHING.md

extern int DAT_0054df34;
extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern short DAT_0067d9d6;
void FUN_00480420();
void FUN_00523130();
void FUN_00532960();
void FUN_0052bd30();

void FUN_0052bcb0()
{
    if (DAT_0054df34 == 0) {
        FUN_00480420();
    } else {
        if (DAT_0057b2ee != 0) {
            FUN_00523130();
        }
        FUN_00532960(0,0,0xc,0,0);
        if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
            DAT_0067d9d6 = 0;
            return;
        } else {
            FUN_0052bd30();
        }
    }
}
