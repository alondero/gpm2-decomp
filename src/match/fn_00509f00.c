// MATCH: exact
// Oracle function at virtual address 0x00509f00.

struct promptlocal { int mm; int rect[4]; };
extern char text_buffer[];
extern int app_instance;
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
    LoadStringA(app_instance, 0x3b58, text_buffer, 0xff);
    aa.mm = (int)text_buffer;
    DAT_0071b9ec = FUN_00507cc0(aa.mm, 1, 0);
    DAT_0055dc10 = FUN_00509e50(0x7f02);
}
