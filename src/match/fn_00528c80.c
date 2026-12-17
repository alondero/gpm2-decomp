// MATCH: exact
// Oracle function at virtual address 0x00528c80. Workflow: docs/MATCHING.md

extern int DAT_0057b2e6[];
extern int DAT_0057b2ee;
extern int DAT_00589fa4;
extern unsigned char DAT_0067db2a;
extern int DAT_006dc704;
extern int DAT_006e8ed0;
extern int DAT_0071760c;
extern unsigned char DAT_0071c51c;
void FUN_004f8bf0();
void FUN_00411d80();
void FUN_00407550();
void FUN_0052a7a0();
void FUN_00528d40();
void FUN_0044e0e0(int a1, int a2, int a3);
void FUN_0044e240();
void FUN_00450010(int param_1);
void FUN_0044ead0(int a1);

void FUN_00528c80()
{
    FUN_004f8bf0();
    DAT_0067db2a = 0;
    DAT_006dc704 = DAT_006e8ed0;
    FUN_00411d80("dumgame.pcx",4);
    FUN_0044e0e0((int)FUN_00528d40,(int)FUN_0052a7a0,(int)FUN_00407550);
    FUN_0044e240(2,(int)&DAT_0071c51c,0x23a,0x199,2,0x400d,1,1,0);
    if (DAT_0057b2ee != 0 && DAT_00589fa4 != 0xc8 && DAT_0057b2e6[0] != DAT_00589fa4) {
        FUN_00450010(DAT_0071760c - 1);
    }
    FUN_0044ead0(0);
}
