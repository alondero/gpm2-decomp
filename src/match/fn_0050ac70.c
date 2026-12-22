// MATCH: exact
// Oracle function at virtual address 0x0050ac70.

extern int network_mode;
extern int DAT_0071b9f0;
extern int DAT_0071b9f4;
extern int DAT_0071b9f8;
void set_window_title();
void set_cursor();
int notice_is_open();
void FUN_0050ab30();
__declspec(dllimport) int __stdcall KillTimer(int, int);

void FUN_0050ac70()
{
    if (DAT_0071b9f0 != 0) {
    }
    DAT_0071b9f0 = 0;
    if (DAT_0071b9f4 != 0) {
        if (KillTimer(0, DAT_0071b9f4) != 0) {
            DAT_0071b9f4 = 0;
        }
    }
    if (network_mode != 0) {
        if (DAT_0071b9f8 != 0) {
            set_window_title(0);
        }
        set_cursor(0x7f00);
        if (notice_is_open() == 0) {
            FUN_0050ab30();
        }
    }
    DAT_0071b9f8 = 0;
}
