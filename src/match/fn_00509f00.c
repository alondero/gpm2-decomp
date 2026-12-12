// MATCH: exact
// Oracle function at virtual address 0x00509f00. Workflow: docs/MATCHING.md

struct promptlocal { int mm; int rect[4]; };
extern char DAT_006dace0[];
extern int DAT_006f7348;
extern int DAT_0071b9ec;
extern int DAT_0055dc10;
int FUN_00507cc0();
int FUN_00509e50();
__declspec(dllimport) int __stdcall GetDesktopWindow();
__declspec(dllimport) int __stdcall GetClientRect(int, int *);
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);

void FUN_00509f00()
{
    struct promptlocal aa;

    GetClientRect(GetDesktopWindow(), aa.rect);
    LoadStringA(DAT_006f7348, 0x3b58, DAT_006dace0, 0xff);
    aa.mm = (int)DAT_006dace0;
    DAT_0071b9ec = FUN_00507cc0(aa.mm, 1, 0);
    DAT_0055dc10 = FUN_00509e50(0x7f02);
}
