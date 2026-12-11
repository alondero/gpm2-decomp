// MATCH: exact
// Oracle function at virtual address 0x004508d0. Workflow: docs/MATCHING.md

extern int DAT_00692fac;
void FUN_004508f0();

void FUN_004508d0()
{
    DAT_00692fac |= 1;
    FUN_004508f0(0, 0);
}
