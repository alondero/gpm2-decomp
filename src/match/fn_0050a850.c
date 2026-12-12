// MATCH: exact
// Oracle function at virtual address 0x0050a850. Workflow: docs/MATCHING.md

extern int DAT_0054e140[];
extern int DAT_0054e6b8;

void FUN_0050a850()
{
    int *pp;
    int mm;

    goto done;
    pp = &DAT_0054e140[DAT_0054e6b8 * 7];
    pp[1] = 0;
    pp[2] = 0;
    for (mm = 0; mm < 4; mm++) {
        pp[mm + 3] = 0;
    }
    DAT_0054e6b8++;
done:
    ;
}
