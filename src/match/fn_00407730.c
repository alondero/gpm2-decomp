// MATCH: exact
// Oracle function at virtual address 0x00407730.

extern int DAT_006e8ee0;
extern int DAT_006e8ee4;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
__declspec(dllimport) int __stdcall KillTimer(int, int);
int FUN_00407920();
int FUN_00407980();
int FUN_0040a840();

void FUN_00407730(void)
{
    KillTimer(DAT_006e932c, 3);
    if (DAT_006e8ef0 == 2) {
        FUN_0040a840();
    }
    if (DAT_006e8ef0 == 10) {
        FUN_00407980();
        ((void (*)(void))DAT_006e8ee4)();
    }
    else {
        FUN_00407920();
        ((void (*)(void))DAT_006e8ee0)();
    }
}
