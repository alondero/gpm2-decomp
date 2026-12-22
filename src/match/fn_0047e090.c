// MATCH: exact
// Oracle function at virtual address 0x0047e090.

extern char text_buffer[];
extern int app_instance;
int strcpy();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_0047e090(int param_1, int param_2)
{
    int pp;

    LoadStringA(app_instance, param_1 + 0x901, (int)text_buffer, 0xff);
    pp = (int)text_buffer;
    strcpy(param_2, pp);
}
