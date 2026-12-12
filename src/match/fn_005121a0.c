// MATCH: exact
// Oracle function at virtual address 0x005121a0. Workflow: docs/MATCHING.md

extern unsigned char DAT_00638b80[];
extern short DAT_00645d00;
extern char DAT_00646080[];
extern unsigned char DAT_0066e510[];
int FUN_00406de0();

void FUN_005121a0()
{
    int aa[4];

    aa[2] = DAT_00638b80[DAT_00645d00];
    aa[3] = DAT_0066e510[DAT_00645d00];
    aa[1] = 0x10;
    aa[0] = 0;
    for (; aa[0] < 0xa; aa[0]++) {
        aa[1] += 0x10;
        FUN_00406de0(&DAT_00646080[aa[0] * 151],0x14,aa[1],0,0xb);
    }
}
