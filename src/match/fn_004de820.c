// MATCH: exact
// Oracle function at virtual address 0x004de820. Workflow: docs/MATCHING.md

extern unsigned char DAT_005c9488;
extern unsigned char DAT_005c9489;
void FUN_0040bd30();
void FUN_004d85a0();

void FUN_004de820()
{
    FUN_0040bd30(0x1d);
    FUN_004d85a0(DAT_005c9489, DAT_005c9488);
}
