// MATCH: exact
// Oracle function at virtual address 0x004d7af0. Workflow: docs/MATCHING.md

extern short DAT_006dc7e0;
extern int DAT_0069c99c;
void FUN_0040bd30();
void FUN_004d85a0();

void FUN_004d7af0()
{
    FUN_0040bd30(0x1d);
    FUN_004d85a0(DAT_006dc7e0, DAT_0069c99c);
}
