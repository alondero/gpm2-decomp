// MATCH: exact
// Oracle function at virtual address 0x005165f0. Workflow: docs/MATCHING.md

extern unsigned char *DAT_00638ba8;
extern short DAT_00638cf0;
extern short DAT_00645d00;
extern short DAT_0067db2c;
extern int DAT_0069c99c;
extern char DAT_006dace0[];
extern int DAT_006f7348;
void FUN_0044fe20();
void FUN_00506c40();
void FUN_00507d60();
void FUN_0050a6f0();
void FUN_00518b90();
__declspec(dllimport) int __stdcall LoadStringA(int,int,int,int);

void FUN_005165f0(void)
{
    int pp;

    DAT_00645d00 = DAT_0069c99c;
    DAT_00638cf0 = *(short *)(DAT_00638ba8 + DAT_0069c99c * 0x606 + 0x24);
    DAT_0067db2c = *(unsigned char *)(DAT_00638ba8 + DAT_0069c99c * 0x606 + 0x26);
    FUN_00518b90();
    FUN_0044fe20(1,1);
    LoadStringA(DAT_006f7348,0x3b21,(int)DAT_006dace0,0xff);
    pp = (int)DAT_006dace0;
    FUN_00507d60(pp,1,0);
    FUN_0050a6f0();
    FUN_00506c40(0x37,0,0xfc,0,&DAT_00645d00,2);
    return;
}
