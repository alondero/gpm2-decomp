// MATCH: exact
// Oracle function at virtual address 0x00504c20. Workflow: docs/MATCHING.md

extern char DAT_0055d430[];

int FUN_00504c20()
{
    int pp;

    pp = 0;
    while (*(int *)&DAT_0055d430[pp * 50] == 1 && pp < 5) {
        pp++;
    }
    if (pp >= 5) {
        return -1;
    } else {
        return pp;
    }
}
