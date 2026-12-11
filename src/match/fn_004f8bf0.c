// MATCH: exact
// Oracle function at virtual address 0x004f8bf0. Workflow: docs/MATCHING.md

extern int DAT_0071b328;
extern char DAT_0071b320;

void FUN_004f8bf0()
{
    if (--DAT_0071b328 < 0) {
        DAT_0071b320 = 0;
    } else {
        DAT_0071b320 = 1;
    }
}
