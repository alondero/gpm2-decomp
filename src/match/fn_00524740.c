// MATCH: exact
// Oracle function at virtual address 0x00524740.

extern int DAT_0054dfac;
extern int DAT_0054dfc8;
extern int DAT_006909fc;
extern int DAT_006e932c;
extern int DAT_00713d40;
extern int DAT_0071c39c;
extern int DAT_0071c3a0;
void FUN_004f4b30();
int FUN_00407550();
int FUN_00524e90();
int FUN_00524a80();
void FUN_0044e0e0(int, int, int);
void FUN_00450010(int);
void FUN_0044e980(int, int, int, int, int);
int FUN_00524f90();
void FUN_0044ead0(int);
void FUN_004f7d80(int, int);
int FUN_00525320();
int FUN_00524fb0();
void FUN_004f78a0(int, int, char *, int, int, int, int);
void FUN_0046f600(int, int, int, int, int, int, int, int);
void FUN_0044e240(int, char *, int, int, int, int, int, int, int);
void FUN_0044e800(int, int, int, int, int);
__declspec(dllimport) int __stdcall SetWindowPos(int, int, int, int, int, int, int);

void FUN_00524740()
{
    DAT_0054dfac = 0;
    DAT_0054dfc8 = 2;
    FUN_004f4b30();
    FUN_0044e0e0((int)FUN_00524a80, (int)FUN_00524e90, (int)FUN_00407550);
    FUN_00450010(0);
    FUN_0044e980(1, 0, 0, 0x280, 0x190);
    DAT_006909fc = (int)FUN_00524f90;
    FUN_0044ead0(0);
    FUN_004f7d80(0, DAT_006e932c);
    FUN_004f78a0(0xa, 0, "Track Edit", 4, (int)FUN_00524fb0, (int)FUN_00525320, (int)FUN_00407550);
    FUN_0046f600(0x32, 0x14, 0x73, 0x2a, 0, 7, (int)&DAT_0071c39c, 0);
    FUN_0046f600(0x32, 0x2d, 0x73, 0x43, 0, 7, (int)&DAT_0071c3a0, 0);
    FUN_0044e240(7, "Set Left", 0x78, 0xf, 2, 0x6e, 5, 0, 0);
    FUN_0044e240(8, "Set Right", 0x78, 0x2d, 2, 0x6e, 5, 0, 0);
    FUN_0044e240(9, "Set As Range", 0x14, 0x49, 3, 0x400d, 0, 0, 0);
    FUN_0044e240(1, "Exit", 0x64, 0xd2, 2, 0x6e, 1, 0, 0);
    FUN_0044e240(2, "Next Segment", 0xa, 0xd2, 2, 0x6e, 1, 0, 0);
    FUN_0044e240(3, "Basic init", 0xa, 0xfa, 2, 0x6e, 1, 0, 0);
    FUN_0044e240(4, "Save Track", 0x64, 0xfa, 2, 0, 0, 0, 0);
    FUN_0044e800(5, 0x14, 0x73, 0xa, 0xa);
    FUN_0044e800(6, 0x14, 0x82, 0xa, 0xa);
    FUN_0044e800(0x19, 0x28, 0x73, 0xa, 0xa);
    FUN_0044e800(0x1a, 0x28, 0x82, 0xa, 0xa);
    FUN_0044e800(0xa, 0x64, 0x73, 0x1e, 0x1e);
    FUN_0044e800(0xb, 0x64, 0x82, 0x1e, 0x1e);
    FUN_0044e240(0xf, "Dir: L->R", 0x82, 0x6e, 2, 0, 0, 0, 0);
    FUN_0044e240(0x10, "Dir: R->L", 0x82, 0x8c, 2, 0, 0, 0, 0);
    FUN_0044e240(0x11, "Vis: L->R", 0xd2, 0x6e, 2, 0, 0, 0, 0);
    FUN_0044e240(0x12, "Vis: R->L", 0xd2, 0x8c, 2, 0, 0, 0, 0);
    FUN_0044e240(0x1e, "Init Pits", 0xa, 0x122, 2, 0x6e, 1, 0, 0);
    FUN_0044e240(0xc, "Dup Dir", 0x64, 0x122, 2, 0, 0, 0, 0);
    FUN_0044e240(0xe, "R 2 End", 0x64, 0x154, 2, 0, 0, 0, 0);
    FUN_0044ead0(0);
    FUN_004f7d80(1, DAT_00713d40);
    SetWindowPos(DAT_00713d40, -1, 0, 0, 0, 0, 0xb);
}
