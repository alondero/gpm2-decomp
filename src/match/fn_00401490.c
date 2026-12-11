// MATCH: exact
// Oracle function at virtual address 0x00401490. Workflow: docs/MATCHING.md

extern int DAT_006b4700;
extern int DAT_006f7380;
extern int DAT_00715054;
int FUN_00403510();
int FUN_00407920();
int FUN_00407980();
int FUN_00408210();
int FUN_004488d0();
int FUN_0044dee0();
int FUN_0044e090();
int FUN_004a3cf0();
int FUN_004a3d20();
int FUN_004b38b0();
int FUN_004f4ae0();
int FUN_00504d70();

void FUN_00401490(void)
{
    FUN_004b38b0();
    FUN_00407920();
    FUN_00407980();
    FUN_004488d0();
    FUN_004f4ae0();
    FUN_00504d70();
    FUN_00403510("scr_cfg.scg", &DAT_006b4700, 0x76);
    FUN_004a3cf0();
    FUN_004a3d20();
    if (DAT_006f7380 != 0) {
        FUN_0044e090(DAT_006f7380);
    }
    if (DAT_00715054 != 0) {
        FUN_0044dee0(0);
    }
    FUN_00408210();
}
