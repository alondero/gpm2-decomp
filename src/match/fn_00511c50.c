// MATCH: partial
// Oracle function at virtual address 0x00511c50. Workflow: docs/MATCHING.md

extern unsigned char DAT_00638b80[];
extern short DAT_00645d00;
extern char DAT_00645db0[];
extern unsigned char DAT_00645e40[];
extern unsigned char DAT_0066e510[];
extern short DAT_0067dbd4;
void FUN_00512530();

void FUN_00511c50(void)
{
    int pp;
    int mm;
    int *jj;

    mm = DAT_00638b80[DAT_00645d00];
    pp = DAT_0066e510[DAT_00645d00];
    jj = (int *)&DAT_00645db0[DAT_00645d00];
    if (DAT_0067dbd4 > 0) {
        DAT_0067dbd4--;
        FUN_00512530(0,DAT_0067dbd4);
    }
    if (mm == pp + 0) {
        return;
    }
    if (*jj + 1 == pp) {
        return;
    }
    if (*jj == 9 && pp == 0) {
        return;
    }
    (*jj)++;
    if (*jj == 10) {
        *jj = 0;
    }
    FUN_00512530(1,DAT_00645e40[*jj + DAT_00645d00 * 10] + 1000);
}
