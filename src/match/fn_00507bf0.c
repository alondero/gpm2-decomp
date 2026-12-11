// MATCH: exact
// Oracle function at virtual address 0x00507bf0. Workflow: docs/MATCHING.md

extern int DAT_0055dc00;

int __fastcall FUN_00507bf0(int param_1)
{
    if (DAT_0055dc00 != 0) {
        return -605;
    } else {
        return 0;
    }
}
