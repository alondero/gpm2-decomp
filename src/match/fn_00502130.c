// MATCH: exact
// Oracle function at virtual address 0x00502130. Workflow: docs/MATCHING.md

extern int DAT_0057b2e6;
extern short DAT_006dc7e0;
extern unsigned char DAT_006dace0[];
extern int DAT_006f7348;
extern int DAT_006e932c;
extern unsigned char DAT_00715080;
void FUN_00508030();
void FUN_0040d760();
void FUN_00507e90();
void FUN_004c3df0();
int FUN_004cf360();
void FUN_004d20a0();
void FUN_004a3d60();
void FUN_004accc0();
int FUN_0044d760();
__declspec(dllimport) int __stdcall LoadStringA(int instance,int id,char *buffer,int length);

void FUN_00502130(int command)
{
    char *text;

    FUN_00508030();
    DAT_006dc7e0 = DAT_0057b2e6;
    FUN_0040d760();
    FUN_00507e90();
    switch (command) {
    case 0x58:
        FUN_004c3df0();
    case 0x59:
        FUN_00507e90();
        break;
    case 0x6f:
        break;
    case 0x20:
        if (DAT_0057b2e6 != 0) {
            LoadStringA(DAT_006f7348,0x3b5e,(char *)DAT_006dace0,0xff);
            text = (char *)DAT_006dace0;
            FUN_0044d760(DAT_006e932c,text,"Grand Prix Manager 2",0);
        }
        DAT_00715080 = 0xff;
        FUN_004accc0();
        break;
    case 0x70:
        FUN_00507e90();
        if (FUN_004cf360() != -1) {
            FUN_004d20a0();
        } else {
            FUN_004a3d60();
        }
        break;
    default:
        DAT_00715080 = 0xff;
        FUN_004accc0();
        break;
    }
}
