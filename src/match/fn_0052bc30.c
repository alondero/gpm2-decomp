// MATCH: exact
// Oracle function at virtual address 0x0052bc30. Workflow: docs/MATCHING.md

extern short DAT_0067d9d0[];
extern short DAT_0067d9d6;
extern short DAT_0067d9d8;
extern short DAT_0067d9da[];
extern short DAT_0067da2c;

void FUN_0052bc30()
{
    int pp;

    for (pp = 0; pp < 3; pp++) {
        DAT_0067d9d0[pp] = -1;
    }
    for (pp = 0; pp < 0x27; pp++) {
    }
    DAT_0067d9da[pp] = -1;
    DAT_0067d9d6 = 0;
    DAT_0067d9d8 = 0;
    DAT_0067da2c = 0;
}
