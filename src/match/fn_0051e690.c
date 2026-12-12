// MATCH: exact
// Oracle function at virtual address 0x0051e690. Workflow: docs/MATCHING.md

extern unsigned char DAT_006dace0[];
extern unsigned char DAT_006dd4f8;
extern unsigned char *DAT_00638ba8;
extern short DAT_00645d00;
extern int DAT_006be744;
extern int DAT_006f7348;
int FUN_00406de0();
void FUN_004039a0();
__declspec(dllimport) int __stdcall LoadStringA(int instance,int id,char *buffer,int size);

void FUN_0051e690(void)
{
    int pp;
    int mm;
    int jj;
    int ww;
    int gg;

    LoadStringA(DAT_006f7348,0x2343,(char *)DAT_006dace0,0xff);
    jj = (int)DAT_006dace0;
    mm = FUN_00406de0(jj,0x14,0x1e,0,0xb);
    DAT_006dd4f8 = 0xdc;
    pp = DAT_00638ba8[DAT_00645d00 * 0x606 + 0x16];
    if (pp < 0 || pp > 8) {
        pp = 0;
        DAT_00638ba8[DAT_00645d00 * 0x606 + 0x16] = pp;
    }
    LoadStringA(DAT_006f7348,pp + 0x2134,(char *)DAT_006dace0,0xff);
    gg = (int)DAT_006dace0;
    FUN_004039a0(gg,mm,DAT_006be744 + 0x1e,0);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348,0x2341,(char *)DAT_006dace0,0xff);
    ww = (int)DAT_006dace0;
    FUN_004039a0(ww,0x154,0x12a,0);
}
