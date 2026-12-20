// MATCH: exact
// Oracle function at virtual address 0x004d6290. Workflow: docs/MATCHING.md

extern int DAT_005c948c;
extern int DAT_005c94d0;
int FUN_0040fba0();
int FUN_004126e0();
int FUN_0044e0e0();
int FUN_0044ead0();
int FUN_004d62f0();
int FUN_004d65c0();
int FUN_004d6660();
int FUN_004d6e60();

__declspec(dllimport) int __stdcall SetTimer(int,int,int,int);

void FUN_004d6290(void)
{
    FUN_0040fba0(0xb);
    FUN_004126e0();
    FUN_0044e0e0((int)FUN_004d62f0,(int)FUN_004d65c0,(int)FUN_004d6660);
    FUN_0044ead0(0);
    DAT_005c948c = (int)FUN_004d6e60;
    DAT_005c94d0 = SetTimer(0,1,0x1f4,DAT_005c948c);
}
