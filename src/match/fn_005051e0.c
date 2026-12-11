// MATCH: exact
// Oracle function at virtual address 0x005051e0. Workflow: docs/MATCHING.md

extern int DAT_0057b2d2;

int FUN_005051e0()
{
    if (DAT_0057b2d2 != 0) {
        return 1;
    } else {
        return 0;
    }
}
