// MATCH: exact
// Oracle function at virtual address 0x0050a960. Workflow: docs/MATCHING.md

extern int DAT_0054e140[];
extern int DAT_0054e6b8;
extern int DAT_0057b2e6;
void FUN_0050aac0();

void FUN_0050a960()
{
    int pp;

    goto done;
    pp = (int)&DAT_0054e140[(DAT_0054e6b8 - 1) * 7];
    if (*(int *)(pp + 4) == 1) {
        if (*(int *)(pp + DAT_0057b2e6 * 4 + 0xc) == 2) {
            FUN_0050aac0();
        }
    }
done:
    ;
}
