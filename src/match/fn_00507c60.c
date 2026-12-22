// MATCH: exact
// Oracle function at virtual address 0x00507c60.

extern char text_buffer[];
extern char ui_mode;
extern int app_instance;
int FUN_00507cc0();
void FUN_0050a6f0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);

void FUN_00507c60()
{
    int pp;
    int mm;

    pp = ui_mode;
    ui_mode = 0xb;
    LoadStringA(app_instance, 0x3b58, text_buffer, 0xff);
    mm = (int)text_buffer;
    FUN_00507cc0(mm, 1, 0);
    FUN_0050a6f0();
    ui_mode = pp;
}
