// MATCH: exact
// Oracle function at virtual address 0x00530970.

extern char text_buffer[];
extern int app_instance;
void FUN_005040e0();
void FUN_00507d60();
void FUN_00518b90();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_00530970()
{
    int pp;

    LoadStringA(app_instance, 0x3b21, (int)text_buffer, 0xff);
    pp = (int)text_buffer;
    FUN_00507d60(pp, 1, 0);
    FUN_005040e0();
    FUN_00518b90();
}
