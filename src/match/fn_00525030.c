// MATCH: exact
// Oracle function at virtual address 0x00525030. Workflow: docs/MATCHING.md

extern int DAT_0054dfac;
extern int DAT_0054dfc8;
extern short DAT_006811aa[];
extern char DAT_00690a10[];
extern int DAT_00713d40;
void FUN_004f86d0();
int sprintf();
void FUN_0044ead0();
void FUN_004f7d80();
void FUN_004f8830();

void FUN_00525030()
{
    FUN_004f86d0(1);
    sprintf((char *)((int)&DAT_00690a10[0] + 0x32),"%d",DAT_006811aa[DAT_0054dfac * 7]);
    sprintf((char *)((int)&DAT_00690a10[0] + 0x64),"%d",DAT_006811aa[DAT_0054dfc8 * 7]);
    FUN_0044ead0(0);
    FUN_004f7d80(1,DAT_00713d40);
    FUN_004f8830();
}
