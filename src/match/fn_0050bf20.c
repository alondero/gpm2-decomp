// MATCH: exact
// Oracle function at virtual address 0x0050bf20. Workflow: docs/MATCHING.md

extern unsigned short DAT_0066e508;
extern int DAT_006e932c;
extern unsigned char DAT_00715080;
int FUN_00411d80();
int FUN_0042bf40();
int FUN_004a77e0();
int FUN_0050bfa0();
int FUN_0050cd80();
int FUN_0051fc00();
__declspec(dllimport) int __stdcall GetSystemMenu(int, int);

void FUN_0050bf20()
{
    FUN_00411d80("dumgame.pcx", 0x104);
    FUN_0042bf40();
    if ((DAT_0066e508 & 8) != 0) {
        FUN_0050bfa0();
    } else {
        FUN_0050cd80();
    }
    DAT_00715080 = 0xff;
    if ((DAT_0066e508 & 8) == 0) {
        FUN_004a77e0();
    } else {
        GetSystemMenu(DAT_006e932c, 1);
        FUN_0051fc00();
    }
}
