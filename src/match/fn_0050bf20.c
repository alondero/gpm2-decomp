// MATCH: exact
// Oracle function at virtual address 0x0050bf20.

extern unsigned short race_flags;
extern int main_window;
extern unsigned char DAT_00715080;
int load_backdrop();
int FUN_0042bf40();
int show_scrutineering_page();
int FUN_0050bfa0();
int FUN_0050cd80();
int show_post_test_report_page();
__declspec(dllimport) int __stdcall GetSystemMenu(int, int);

void FUN_0050bf20()
{
    load_backdrop("dumgame.pcx", 0x104);
    FUN_0042bf40();
    if ((race_flags & 8) != 0) {
        FUN_0050bfa0();
    } else {
        FUN_0050cd80();
    }
    DAT_00715080 = 0xff;
    if ((race_flags & 8) == 0) {
        show_scrutineering_page();
    } else {
        GetSystemMenu(main_window, 1);
        show_post_test_report_page();
    }
}
