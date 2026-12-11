// MATCH: exact
// Oracle function at virtual address 0x00530970. Workflow: docs/MATCHING.md

extern char DAT_006dace0[];
extern int DAT_006f7348;
void FUN_005040e0();
void FUN_00507d60();
void FUN_00518b90();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_00530970()
{
    int pp;

    LoadStringA(DAT_006f7348, 0x3b21, (int)DAT_006dace0, 0xff);
    pp = (int)DAT_006dace0;
    FUN_00507d60(pp, 1, 0);
    FUN_005040e0();
    FUN_00518b90();
}
