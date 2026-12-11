// MATCH: exact
// Oracle function at virtual address 0x004b39b0. Workflow: docs/MATCHING.md

extern int DAT_0061b258;
extern int DAT_005caf60;
extern unsigned short DAT_006b4754;
extern int DAT_006e932c;
void FUN_004b3770();

void FUN_004b39b0()
{
    DAT_0061b258 = 0;
    DAT_005caf60 = 0;
    if ((DAT_006b4754 & 1) != 0) {
        FUN_004b3770(0, DAT_006e932c, "none");
    }
}
