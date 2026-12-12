// MATCH: exact
// Oracle function at virtual address 0x005184a0. Workflow: docs/MATCHING.md

extern int DAT_0069c994;
extern int DAT_006e932c;
extern int DAT_006f7344;
extern int DAT_0071508c;
extern int DAT_0071c0c4;
void FUN_00403340();
void FUN_00405b30();
void FUN_004066b0(int,int,int,int,int,int);
void FUN_00406770();
void FUN_004f7d80();
void FUN_004f86d0();
void FUN_004f8830();
void FUN_00507e90();
int FUN_00518310();
void FUN_00518580();
void FUN_005185e0();
void FUN_00518af0();
void FUN_005232f0();
void FUN_00527040();
void FUN_00533c40();

int FUN_005184a0(int mode)
{
    if (FUN_00518310(mode) == 0) {
        return 0;
    }
    DAT_0069c994 = mode;
    FUN_00403340("pgmfont.edy",DAT_006f7344,0x2e40);
    FUN_00518580();
    FUN_00507e90();
    FUN_004f86d0(0);
    FUN_005232f0();
    FUN_00527040();
    FUN_00405b30((int)&DAT_0071c0c4,0,0,1,FUN_005185e0,FUN_00518af0);
    DAT_0071508c |= 0x20;
    FUN_004066b0(0,0,0,0x280,0x1cc,0x400d);
    FUN_004f7d80(0,DAT_006e932c);
    FUN_00406770(0);
    FUN_004f8830();
    FUN_00533c40();
    return 1;
}
