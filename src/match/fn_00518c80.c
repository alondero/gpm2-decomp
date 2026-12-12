// MATCH: exact
// Oracle function at virtual address 0x00518c80. Workflow: docs/MATCHING.md

extern short DAT_00645d02;
extern int DAT_0069c994;
extern int DAT_0069ec0e[];
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006e8a00[];
extern int DAT_006e932c;
extern int DAT_006f7348;
void FUN_004421c0();
void FUN_0044d760();
void FUN_004b3530();
__declspec(dllimport) int __stdcall LoadStringA(int,int,char *,int);

void FUN_00518c80()
{
    struct {
        int body;
        int title;
    } s;

    if (((unsigned char *)&DAT_0069ec0e[DAT_006dc7e0 * 926])[0] >= 2) {
        LoadStringA(DAT_006f7348,0x1d9c,DAT_006e8a00,0xff);
        s.title = (int)DAT_006e8a00;
        LoadStringA(DAT_006f7348,0x1d9e,DAT_006dace0,0xff);
        s.body = (int)DAT_006dace0;
        FUN_0044d760(DAT_006e932c,s.body,s.title,0);
    } else {
        FUN_004b3530(3,0);
        DAT_00645d02 = 7;
        DAT_0069c994 = DAT_006dc7e0;
        FUN_004421c0();
    }
}
