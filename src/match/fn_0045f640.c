// MATCH: exact
// Oracle function at virtual address 0x0045f640. Workflow: docs/MATCHING.md

extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_006b4780[];
void FUN_00406de0();

void FUN_0045f640()
{
    FUN_00406de0((int)&DAT_006b4780[DAT_0069c994 * 432 + DAT_0069c998 * 144] + 0x6a, 0x21, 0xd7, 0, 0xb);
}
