// MATCH: exact
// Oracle function at virtual address 0x00511b00. Workflow: docs/MATCHING.md

extern unsigned char DAT_00638b80[];
extern unsigned char DAT_00645db0[];
extern unsigned char DAT_00645e40[];
extern short DAT_00645d00;
extern unsigned char DAT_0066e510[];
extern unsigned char DAT_0067dbe0[];
void FUN_00512530();

void FUN_00511b00(int param_1)
{
    int pp;

    pp = 0;
    if (DAT_0067dbe0[DAT_00645d00] != param_1 || param_1 == 7 || param_1 == 8) {
        FUN_00512530(1,param_1 + 0x3e8);
        DAT_00645e40[DAT_00645d00 * 10 + DAT_0066e510[DAT_00645d00]] = param_1;
        DAT_0067dbe0[DAT_00645d00] = param_1;
        DAT_00645db0[DAT_00645d00] = DAT_0066e510[DAT_00645d00];
        DAT_0066e510[DAT_00645d00]++;
        if (DAT_0066e510[DAT_00645d00] == 10) {
            DAT_0066e510[DAT_00645d00] = 0;
        }
        if (DAT_00638b80[0 + DAT_00645d00] == DAT_0066e510[DAT_00645d00]) {
            DAT_00638b80[DAT_00645d00]++;
            if (DAT_00638b80[DAT_00645d00] == 10) {
                DAT_00638b80[DAT_00645d00] = 0;
            }
        }
    }
}
