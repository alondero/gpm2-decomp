// MATCH: exact
// Oracle function at virtual address 0x0052b340. Workflow: docs/MATCHING.md

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00589fa4;
extern short DAT_00645d00;
extern short DAT_0067d9d6;
extern int DAT_00692fdc;
extern short DAT_006dc7e0;
extern int DAT_00717610;
void FUN_00506c40();
void FUN_00519760();
void FUN_0052b420();
void FUN_0052b560();
void FUN_0052bcb0();

void FUN_0052b340(void)
{
    switch (DAT_00717610) {
    case 1:
        if (DAT_0057b2ee != 0 && DAT_0057b2e6 + 0 == DAT_00589fa4) {
            FUN_00506c40(0x64,0,0xfe,0,&DAT_006dc7e0,1);
        }
        DAT_00645d00 = DAT_00692fdc;
        if (DAT_0067d9d6 != 0) {
            FUN_0052bcb0();
        } else {
            FUN_00519760();
        }
        break;
    case 2:
        FUN_0052b560();
        break;
    case 3:
        FUN_0052b420(1);
        break;
    case 4:
        FUN_0052b420(-1);
        break;
    }
}
