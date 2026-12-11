// MATCH: exact
// Oracle function at virtual address 0x0050aac0. Workflow: docs/MATCHING.md

extern int DAT_0054e140[];
extern int DAT_0054e6b8;

void FUN_0050aac0()
{
    char aa[20];

    goto done;
    if (DAT_0054e6b8 != 0) {
        *(int *)&aa[14] = DAT_0054e140[(DAT_0054e6b8 - 1) * 7];
        *(int *)&aa[2] = 0xc;
        aa[0] = 1;
        DAT_0054e6b8--;
    }
done:
    ;
}
