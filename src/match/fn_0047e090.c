// MATCH: exact
// Oracle function at virtual address 0x0047e090. Workflow: docs/MATCHING.md

extern char DAT_006dace0[];
extern int DAT_006f7348;
int strcpy();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_0047e090(int param_1, int param_2)
{
    int pp;

    LoadStringA(DAT_006f7348, param_1 + 0x901, (int)DAT_006dace0, 0xff);
    pp = (int)DAT_006dace0;
    strcpy(param_2, pp);
}
