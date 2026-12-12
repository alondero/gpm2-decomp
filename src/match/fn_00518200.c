// MATCH: exact
// Oracle function at virtual address 0x00518200. Workflow: docs/MATCHING.md

extern unsigned char DAT_0071be94;
extern int DAT_0057b2ee;
extern unsigned char DAT_006510d0;
extern int DAT_005caf60;
void FUN_00507f90();
void FUN_00523390();
void FUN_005185a0();
void FUN_004f55b0();
void FUN_00520e30();
void FUN_004f50e0();
void FUN_00406e20();
void FUN_00481230();
void FUN_004b3f60();
void FUN_0040fa50();
void FUN_00411d80();
void FUN_00412760();
void FUN_0044ead0();
void FUN_004810e0();
void FUN_004875a0();
void FUN_00509e50();

void FUN_00518200(void)
{
    if (DAT_0071be94 != 0) {
        return;
    }
    DAT_0071be94 = 1;
    if (DAT_0057b2ee != 0) {
        FUN_00507f90(0x1388);
    }
    DAT_0071be94 = 0;
    FUN_00523390();
    FUN_005185a0();
    FUN_004f55b0();
    FUN_00520e30();
    FUN_004f50e0(0);
    if (DAT_006510d0 == 0x14) {
        FUN_00406e20(0);
        FUN_00481230(1);
    } else if (DAT_006510d0 >= 1 && DAT_006510d0 <= 0xa) {
        FUN_004b3f60();
        FUN_0040fa50(1);
        FUN_00411d80("dumrace.pcx", 0x104);
        FUN_00406e20(4);
        FUN_00412760();
        DAT_005caf60 = 0;
        FUN_0044ead0(0);
        FUN_004810e0();
    }
    FUN_004f55b0();
    FUN_004875a0();
    FUN_00509e50(0x7f00);
}
