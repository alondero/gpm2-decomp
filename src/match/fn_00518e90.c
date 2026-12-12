// MATCH: exact
// Oracle function at virtual address 0x00518e90. Workflow: docs/MATCHING.md

extern unsigned char DAT_006dace0[];
extern unsigned char DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_006f7390;
void FUN_0040bd30();
void FUN_004039a0();
void FUN_004091c0();
__declspec(dllimport) int __stdcall LoadStringA(int instance,int id,char *buffer,int size);

void FUN_00518e90(void)
{
    int pp;
    int mm;
    int jj;
    int ww;
    int gg;

    mm = 0;
    pp = 0x32;
    FUN_0040bd30(0x31);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348,0x1d92,(char *)DAT_006dace0,0xff);
    jj = (int)DAT_006dace0;
    FUN_004039a0(jj,pp,0x5a,0);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348,0x2321,(char *)DAT_006dace0,0xff);
    gg = (int)DAT_006dace0;
    FUN_004039a0(gg,pp,0x41,0);
    DAT_006dd4f8 = 0xb;
    for (; mm < 6; mm++) {
        FUN_004091c0(0,0xc8,mm * 25 + 0x96,0x14,0x14,(int)&DAT_006f7390);
        LoadStringA(DAT_006f7348,mm + 0x1d93,(char *)DAT_006dace0,0xff);
        ww = (int)DAT_006dace0;
        FUN_004039a0(ww,pp,mm * 25 + 0x96,0);
    }
}
