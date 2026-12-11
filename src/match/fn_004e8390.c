// MATCH: exact
// Oracle function at virtual address 0x004e8390. Workflow: docs/MATCHING.md

extern char DAT_005b4300[];
void FUN_004e5b00();

void FUN_004e8390()
{
    int pp;

    for (pp = 0; pp < 0x36; pp = pp + 1) {
        FUN_004e5b00(DAT_005b4300, 5, pp, 0);
    }
}
