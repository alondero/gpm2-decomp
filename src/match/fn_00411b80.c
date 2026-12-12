// MATCH: exact
// Oracle function at virtual address 0x00411b80. Workflow: docs/MATCHING.md

extern unsigned char DAT_00589fc8;
extern char DAT_006dd3f0[];
int FUN_004ac150();
int FUN_005068a0();
int FUN_00507f90();
int sprintf();

void FUN_00411b80(int param_1)
{
    char aa[200];

    DAT_00589fc8 = param_1;
    sprintf(aa, "%s\\SaveGame.GPS", DAT_006dd3f0);
    FUN_004ac150(1, aa);
    FUN_00507f90(0x7d0);
    FUN_005068a0(0xfe, aa, param_1);
}
