// MATCH: exact
// Oracle function at virtual address 0x0050bbd0. Workflow: docs/MATCHING.md

extern unsigned char *DAT_00638ba8;
extern short DAT_00645d00;
int FUN_004a1f20();

int FUN_0050bbd0(int mode,int start)
{
    int pp;
    int mm;
    int jj;
    int ww;

    jj = 0;
    ww = DAT_00645d00;
    DAT_00645d00 = 0xffff;
    for (; jj < 3; jj++) {
        pp = jj + start;
        if (pp > 2) {
            pp -= 3;
        }
        mm = FUN_004a1f20(pp,mode);
        if (DAT_00645d00 != mm && *(unsigned char *)(DAT_00638ba8 + mm * 0x606 + 0x514) < 8) {
            DAT_00645d00 = ww;
            return pp;
        }
    }
    DAT_00645d00 = ww;
    return start;
}
