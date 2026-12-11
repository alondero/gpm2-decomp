// MATCH: exact
// Oracle function at virtual address 0x00494020. Workflow: docs/MATCHING.md

extern unsigned short DAT_0066e508;
void FUN_004877e0();
void FUN_0044ead0();

void FUN_00494020()
{
    if (DAT_0066e508 & 8) {
    } else {
        FUN_004877e0();
        FUN_0044ead0(0);
    }
}
