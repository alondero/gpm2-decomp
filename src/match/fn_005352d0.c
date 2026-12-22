// MATCH: exact
// Oracle function at virtual address 0x005352d0.

extern int DAT_005498a0;
extern int DAT_0054cca4;
extern int network_player;
extern int DAT_0071c8dc;
extern int DAT_0071c8e4;
int __stdcall DdeClientTransaction(int, int, int, int, int, int, int, int);
int __stdcall DdeDisconnect(int);
void FUN_00535e20();
int __stdcall DdeCreateStringHandleA(int, char *, int);
int __stdcall DdeNameService(int, int, int, int);
int __stdcall DdeFreeStringHandle(int, int);
void FUN_00537960();

int FUN_005352d0()
{
    int pp;

    if (network_player != 0) {
        DdeClientTransaction(0, 0, DAT_0071c8e4, DAT_0054cca4, 1, 0x8040, -1, 0);
    }
    DdeDisconnect(DAT_0071c8e4);
    FUN_00535e20(DAT_0071c8dc);
    pp = DdeCreateStringHandleA(DAT_0071c8dc, "Grand Prix Manager 2", 0);
    DdeNameService(DAT_0071c8dc, pp, 0, 2);
    DdeFreeStringHandle(DAT_0071c8dc, pp);
    FUN_00537960();
    DAT_005498a0 = 0;
    return 0;
}
