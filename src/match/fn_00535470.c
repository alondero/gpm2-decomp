// MATCH: exact
// Oracle function at virtual address 0x00535470.

extern int DAT_0071c804;
extern int DAT_0071c808;
int FUN_005353e0();
int __stdcall DdePostAdvise(int, int, int);
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void post_dde_advise(int instance, int topic, int item)
{
    DdePostAdvise(instance, topic, item);
    return;
    DAT_0071c804 = (int)FUN_005353e0;
    DAT_0071c808 = SetTimer(0, 1, 0x7d0, DAT_0071c804);
}
