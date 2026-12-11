// MATCH: exact
// Oracle function at virtual address 0x0040fa50. Workflow: docs/MATCHING.md

extern int DAT_006f7380;
extern int DAT_006dacd0;
void FUN_0040fae0();
extern int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);

void FUN_0040fa50(int param_1)
{
    FUN_0040fae0("remapfli.dat", 0);
    if (param_1 != 0) {
        WinGBitBlt(DAT_006dacd0, 0, 0, 0x280, 0x1cc, DAT_006f7380, 0, 0);
    }
}
