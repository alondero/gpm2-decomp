// MATCH: exact
// Oracle function at virtual address 0x00507c60. Workflow: docs/MATCHING.md

extern char DAT_006dace0[];
extern char DAT_006e8ef0;
extern int DAT_006f7348;
int FUN_00507cc0();
void FUN_0050a6f0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);

void FUN_00507c60()
{
    int pp;
    int mm;

    pp = DAT_006e8ef0;
    DAT_006e8ef0 = 0xb;
    LoadStringA(DAT_006f7348, 0x3b58, DAT_006dace0, 0xff);
    mm = (int)DAT_006dace0;
    FUN_00507cc0(mm, 1, 0);
    FUN_0050a6f0();
    DAT_006e8ef0 = pp;
}
