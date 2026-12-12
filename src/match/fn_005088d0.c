// MATCH: exact
// Oracle function at virtual address 0x005088d0. Workflow: docs/MATCHING.md

extern unsigned char DAT_00541eac;
extern int DAT_0057b294;
extern unsigned char DAT_0071b940;
extern int DAT_0071b974;
void FUN_00507f90();
int FUN_00509b20();

int FUN_005088d0()
{
    if (DAT_00541eac == 4 || DAT_0071b940 != 0) {
        DAT_0071b940++;
        if (DAT_0071b940 >= 0xa) {
            FUN_00507f90(0x7d0);
            DAT_0071b974 = 1;
            DAT_0071b940 = 0;
            DAT_0057b294 = 0;
            FUN_00509b20();
            return 1;
        }
    }
    return 0;
}
