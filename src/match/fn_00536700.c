// MATCH: exact
// Oracle function at virtual address 0x00536700.

extern int DAT_0054cb90;
extern unsigned char DAT_0054ccb0[];
extern unsigned char DAT_0071c810[];
int FUN_00535f40();
int strcmp();
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int handle, int item, int message, int wparam, int lparam);

void FUN_00536700(int handle)
{
    int this_wparam;
    int mm;
    int i;
    int the_lparam;

    this_wparam = 0;
    SendDlgItemMessageA(handle, 0x3f5, 0x14b, 0, 0);
    mm = FUN_00535f40((int)&DAT_0054cb90);
    for (the_lparam = 0; the_lparam < 0xd; the_lparam++) {
        for (i = 0; i < 4; i++) {
            if (strcmp((char *)(DAT_0071c810 + the_lparam * 10), (char *)(DAT_0054ccb0 + i * 70 + 0x18)) == 0) {
                break;
            }
        }
        if (i < 4 && i != (mm + 0)) {
            continue;
        }
        {
            SendDlgItemMessageA(handle, 0x3f5, 0x143, 0, (int)(DAT_0071c810 + the_lparam * 10));
            SendDlgItemMessageA(handle, 0x3f5, 0x151, this_wparam, the_lparam);
            this_wparam++;
        }
    }
    SendDlgItemMessageA(handle, 0x3f5, 0x14d, -1, (int)(DAT_0054ccb0 + mm * 70 + 0x18));
}
