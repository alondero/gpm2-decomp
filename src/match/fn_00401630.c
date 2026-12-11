// MATCH: exact
// Oracle function at virtual address 0x00401630. Workflow: docs/MATCHING.md

extern int DAT_006be730;
extern int DAT_006be734;
extern short DAT_006dc7e0;
extern int DAT_006e8b04;
extern int DAT_006f7380;
extern char DAT_00715070;
int FUN_004037b0();
int FUN_00407da0();
extern int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);

int FUN_00401630(int param_1, int param_2)
{
    if (DAT_006f7380 != 0) {
        if (DAT_00715070 == 1) {
            FUN_00407da0(0x208, 0xb9, 0x226, 0xd4, 0xb);
            FUN_004037b0(DAT_006be730, 0x20d, 0xbe, 0xa);
            FUN_004037b0(DAT_006be734, 0x20d, 0xcb, 0xa);
            FUN_004037b0(DAT_006dc7e0, 0x20d, 0xdf, 0);
            FUN_004037b0(DAT_006e8b04, 0x20d, 0xf3, 0);
        }
        WinGBitBlt(param_2, 0, 0, 0x27e, 0x1cb, DAT_006f7380, 0, 0);
    }
    return 1;
}
