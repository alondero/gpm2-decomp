// MATCH: exact
// Oracle function at virtual address 0x00530060. Workflow: docs/MATCHING.md

extern char DAT_0071c770[];
int FUN_004f8bf0();
int FUN_004112e0();
int FUN_00407550();
void FUN_004a2100();
int FUN_005300e0();
int FUN_00530520();
void FUN_0044e0e0();
void FUN_0044e240();
void FUN_0044ead0();

void FUN_00530060()
{
    FUN_004f8bf0();
    if (FUN_004112e0() != 0) {
        FUN_004a2100(FUN_00407550);
    }
    FUN_0044e0e0(FUN_005300e0,FUN_00530520,FUN_00407550);
    FUN_0044e240(2,DAT_0071c770,0x23a,0x199,0,0x400d,0,1,0);
    FUN_0044ead0(0);
}
