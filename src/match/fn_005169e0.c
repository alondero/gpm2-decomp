// MATCH: exact
// Oracle function at virtual address 0x005169e0. Workflow: docs/MATCHING.md

extern int DAT_006be744[];
extern char DAT_006dace0[];
extern int DAT_006e8eec[];
extern int DAT_006e9330;
extern int DAT_006f7348;
extern int DAT_006f734c;
void FUN_00406de0();
void FUN_00407de0();
void FUN_00427b70();
int FUN_00514f50();
__declspec(dllimport) int __stdcall LoadStringA(int,int,int,int);

void FUN_005169e0(void)
{
    int pp;
    int mm;

    pp = 0;
    FUN_00427b70(DAT_006e8eec[0],DAT_006be744[0],DAT_006f734c,DAT_006e9330,0x1e);
    FUN_00407de0(DAT_006e8eec[0],DAT_006be744[0],DAT_006f734c + DAT_006e8eec[0],DAT_006e9330 + DAT_006be744[0],0xa,0xa,0);
    for (; pp < 4; pp++) {
        LoadStringA(DAT_006f7348,FUN_00514f50(pp + 7),(int)DAT_006dace0,0xff);
        mm = (int)DAT_006dace0;
        FUN_00406de0(mm,8,pp * 0x10 + 5,0,0xdc);
    }
}
