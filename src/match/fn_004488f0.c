// MATCH: exact
// Oracle function at virtual address 0x004488f0. Workflow: docs/MATCHING.md

void FUN_00403340();
void FUN_004091c0();

void FUN_004488f0()
{
    char aa[1680];

    FUN_00403340("timearea.edy", aa, 0x690);
    FUN_004091c0(0, 0xf5, 0, 0x50, 0x15, aa);
}
