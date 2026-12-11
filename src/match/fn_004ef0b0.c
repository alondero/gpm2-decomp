// MATCH: exact
// Oracle function at virtual address 0x004ef0b0. Workflow: docs/MATCHING.md

extern int DAT_005b04b4;
void FUN_004eec70();

void FUN_004ef0b0()
{
    FUN_004eec70();
    goto done;
    if (DAT_005b04b4 != 0) {
    } else {
        FUN_004eec70();
    }
done:
    ;
}
