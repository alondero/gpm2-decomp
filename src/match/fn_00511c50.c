// MATCH: exact
// Oracle function at virtual address 0x00511c50.

extern unsigned char DAT_00638b80[];
extern short focus_car;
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

    mm = DAT_00638b80[focus_car];
    pp = DAT_0066e510[focus_car];
    jj = (int *)&DAT_00645db0[focus_car];
    if (DAT_0067dbd4 > 0) {
        DAT_0067dbd4--;
        FUN_00512530(0, DAT_0067dbd4);
    }
    if (mm == pp + 0) {
        return;
    }
    if (*jj + 1 == pp || (*jj == 9 && pp == 0)) {
        return;
    }
    (*jj)++;
    if (*jj == 10) {
        *jj = 0;
    }
    FUN_00512530(1, DAT_00645e40[*jj + focus_car * 10] + 1000);
}
