// MATCH: exact
// Oracle function at virtual address 0x005351e0. Workflow: docs/MATCHING.md

extern int DAT_0054cb04;
__declspec(dllimport) int __stdcall FindWindowA(char *,int);
__declspec(dllimport) unsigned int __stdcall WinExec(char *,unsigned int);

int FUN_005351e0()
{
    unsigned int pp;

    DAT_0054cb04 = FindWindowA("NetDDEMainWdw",0);
    if (DAT_0054cb04 == 0) {
        pp = WinExec("NETDDE.EXE",8);
        if (pp <= 0x1f) {
            return 0;
        }
        DAT_0054cb04 = FindWindowA("NetDDEMainWdw",0);
    }
    return 1;
}
