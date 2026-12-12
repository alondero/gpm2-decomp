// MATCH: exact
// Oracle function at virtual address 0x00519670. Workflow: docs/MATCHING.md

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00589fa4;
extern short DAT_00645d02;
extern short DAT_0067d9d6;
extern short DAT_006dc7e0;
extern int DAT_00713cf0;
extern char DAT_0071c1f0[];
extern int DAT_00717610;
void FUN_00403340();
void FUN_0044fe20();
void FUN_004e8650();
void FUN_00506c40();
void FUN_00509e50();
void FUN_00519760();
void FUN_0052bcb0();
void FUN_00533b50();

void FUN_00519670(void)
{
    switch (DAT_00717610) {
    case 0:
        break;
    case 1:
        if (DAT_0057b2ee != 0 && DAT_0057b2e6 + 0 == DAT_00589fa4) {
            FUN_00506c40(0x64,0,0xfe,0,&DAT_006dc7e0,1);
            FUN_0044fe20(1,1);
            FUN_00509e50(0x7f02);
        }
        if (DAT_00645d02 == 10) {
            FUN_004e8650();
        } else if (DAT_0067d9d6 != 0) {
            FUN_0052bcb0();
        } else {
            FUN_00403340((int)DAT_0071c1f0,DAT_00713cf0,0x5a68);
            FUN_00533b50();
            FUN_00519760();
        }
        break;
    }
}
