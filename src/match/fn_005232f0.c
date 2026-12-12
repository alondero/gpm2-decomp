// MATCH: exact
// Oracle function at virtual address 0x005232f0. Workflow: docs/MATCHING.md

extern int DAT_006e932c;
__declspec(dllimport) int __stdcall GetSystemMenu(int,int);
__declspec(dllimport) int __stdcall GetSubMenu(int,int);
__declspec(dllimport) int __stdcall EnableMenuItem(int,int,int);

void FUN_005232f0()
{
    int pp;
    int mm;

    pp = GetSystemMenu(DAT_006e932c,0);
    mm = GetSubMenu(pp,7);
    EnableMenuItem(mm,0x9c4b,1);
    EnableMenuItem(mm,0x9c4c,1);
    EnableMenuItem(mm,0x9c4d,1);
    mm = GetSubMenu(pp,8);
    EnableMenuItem(mm,0x9c4f,1);
    EnableMenuItem(mm,0x9c5f,1);
}
