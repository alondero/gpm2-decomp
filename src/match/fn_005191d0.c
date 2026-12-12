// MATCH: exact
// Oracle function at virtual address 0x005191d0. Workflow: docs/MATCHING.md

extern unsigned char DAT_0067db2a;
extern int DAT_006e8ed0;
extern int DAT_006dc704;
extern int DAT_0069c994;
extern int DAT_0057b2ee;
extern int DAT_00589fa4;
extern int DAT_0057b2e6;
extern int DAT_0071760c;
extern int DAT_006e932c;
extern unsigned char DAT_0071c170[];
int FUN_004112e0();
void FUN_004a2050();
int FUN_00407550();
void FUN_0050ac70();
void FUN_004edd10();
void FUN_004f8bf0();
void FUN_00519340();
void FUN_00525ae0();
void FUN_0052aa10();
void FUN_0044e0e0();
int FUN_00519670();
int FUN_00519530();
void FUN_0044e240();
void FUN_00450010();
void FUN_0044ead0();
void FUN_004f7d80();

void FUN_005191d0(void)
{
    if (FUN_004112e0() != 0) {
        FUN_004a2050((int)FUN_00407550,0);
    }
    FUN_0050ac70();
    FUN_004edd10(0);
    FUN_004f8bf0();
    DAT_0067db2a = 0;
    DAT_006dc704 = DAT_006e8ed0;
    switch (DAT_0069c994) {
    case 2:
    case 12:
        FUN_00519340(DAT_0069c994);
        break;
    case 10:
        FUN_00525ae0();
        break;
    case 4:
        FUN_0052aa10();
        break;
    default:
        FUN_0044e0e0((int)FUN_00519530,(int)FUN_00519670,(int)FUN_00407550);
        FUN_0044e240(2,(int)DAT_0071c170,0x23a,0x199,0,0x400d,0,1,0);
        if (DAT_0057b2ee != 0 && DAT_00589fa4 != 0xc8 && DAT_0057b2e6 != DAT_00589fa4) {
            FUN_00450010(DAT_0071760c - 1);
        }
        FUN_0044ead0(0);
        break;
    }
    FUN_004f7d80(0,DAT_006e932c);
}
