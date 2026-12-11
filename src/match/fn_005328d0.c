// MATCH: exact
extern int DAT_0054dfa8;
extern int DAT_0054dfd0;
extern int DAT_0054e128;
void FUN_00532910();
void __stdcall FUN_00532930(int a, int b, int c, int d);
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void FUN_005328d0(int arg)
{
    DAT_0054dfa8 = arg;
    FUN_00532910();
    DAT_0054dfd0 = (int)FUN_00532930;
    DAT_0054e128 = SetTimer(0, 0, 0x2710, DAT_0054dfd0);
}
