// MATCH: exact
// Oracle function at virtual address 0x00516d50. Workflow: docs/MATCHING.md

extern char DAT_006dace0[];
extern int DAT_006e932c;
extern int DAT_006f7348;
int FUN_00405b30();
int FUN_00405c90();
int FUN_00406770();
int FUN_004f7d80();
int FUN_00516dd0();
int FUN_00517040();
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);

void FUN_00516d50()
{
    int pp;

    LoadStringA(DAT_006f7348, 0x1cb8, DAT_006dace0, 0xff);
    pp = (int)DAT_006dace0;
    FUN_00405b30(pp, 0x140, 0xe0, 0, FUN_00516dd0, FUN_00517040);
    FUN_00405c90(2);
    FUN_00406770(0);
    FUN_004f7d80(0, DAT_006e932c);
}
