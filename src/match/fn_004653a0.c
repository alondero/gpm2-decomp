// MATCH: exact
// STUCK: clamp sequence stays in eax across both ifs (documented asm-shape pattern)
// Oracle function at virtual address 0x004653a0.

extern unsigned int DAT_00680408;
extern char DAT_0069eb30;
extern char DAT_006b3d28;
extern int DAT_006be730;
extern short DAT_006dc7e0;
extern unsigned int DAT_006e576c;
extern int DAT_00715090;
int FUN_00406e20(int param_1);
int FUN_00407470();
int FUN_004650b0(void);

void FUN_004653a0(void)
{
    short *psVar2;

    psVar2 = (short *)(&DAT_0069eb30 + DAT_006dc7e0 * 0xe78 + DAT_00680408 * 0x18 + 0x36c);
    switch(DAT_00715090) {
    case 0:
        FUN_00406e20(0);
        break;
    case 1:
        *psVar2 = (DAT_006e576c - DAT_006be730) - 10;
        break;
    case 2:
        (*psVar2)--;
        break;
    case 3:
        (*psVar2)++;
        break;
    }
    if (DAT_00715090 != 0) {
        *psVar2 = ((*psVar2 < 100 ? *psVar2 : 100) > 0) ?
            (*psVar2 < 100 ? *psVar2 : 100) : 0;
        DAT_006b3d28 = 1;
        FUN_004650b0();
        FUN_00407470();
    }
}
