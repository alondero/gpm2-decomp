// MATCH: exact
// Oracle function at virtual address 0x00443460.

#include "team.h"

extern int DAT_00589fdc;
extern short DAT_00645d02;
extern int DAT_0066d1a4;
extern unsigned char DAT_006973d8;
extern char DAT_006973d9;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_006b65f0[];
extern char DAT_006b6604[];
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int active_control;
extern int FUN_0040bd30();
extern int FUN_0043cc80();
extern int FUN_004428c0();
extern int FUN_00442a60();
extern int FUN_00443160();
extern int FUN_00443f30();
extern int show_area();
extern int FUN_0044d760();
extern int FUN_0046a170();
extern int book_payment();
extern int restore_area();
extern int FUN_004a6370();
extern int FUN_004a63b0();
extern int FUN_00518d50();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_00443460(void)
{
#pragma pack(push, 1)
    struct {
        int local_f0;
        int local_ec;
        int local_e8;
        int local_e4;
        int local_e0;
        int local_dc;
        int local_d8;
        int local_d4;
        int local_d0;
        int local_cc;
        char local_c8[200];
    } _f;
#pragma pack(pop)

    _f.local_cc = DAT_006973d8;
    _f.local_d0 = _f.local_cc % 5 * 0x51 + 0x21;
    _f.local_d4 = (_f.local_cc / 5 & 3) * 0x64 + 0x32;
    switch (active_control) {
        return;
    case 1:
        if (DAT_00645d02 == 0) {
            teams[DAT_0069c994].home_circuit = (char)DAT_006973d8;
            teams[DAT_0069c994].home_country = DAT_006973d9;
        }
        else {
            _f.local_d8 = FUN_00443160(player_team, DAT_006973d8);
            if ((unsigned int)teams[player_team].cash >= _f.local_d8) {
                LoadStringA(app_instance, 0x1da6, (int)text_buffer, 0xff);
                _f.local_dc = (int)text_buffer;
                sprintf((int)_f.local_c8, _f.local_dc, (int)(DAT_006b65f0 + DAT_006973d8 * 0x94), FUN_004a6370(_f.local_d8), FUN_004a63b0(0x7d0));
                LoadStringA(app_instance, 0x1d9c, (int)title_buffer, 0xff);
                _f.local_e0 = (int)title_buffer;
                if (FUN_0044d760(main_window, (int)_f.local_c8, _f.local_e0, 4) == 6) {
                    book_payment(player_team, 0x15, FUN_00443160(player_team, DAT_006973d8));
                    FUN_00518d50(1, DAT_006973d8);
                }
            }
            else {
                LoadStringA(app_instance, 0x21ea, (int)title_buffer, 0xff);
                _f.local_e4 = (int)title_buffer;
                LoadStringA(app_instance, 0x21e9, (int)text_buffer, 0xff);
                _f.local_e8 = (int)text_buffer;
                FUN_0044d760(main_window, _f.local_e8, _f.local_e4, 0);
                FUN_00518d50(0, 0);
            }
            return;
        }
    case 2:
        if (DAT_00645d02 == 0) {
            FUN_0040bd30(0x63);
            if (DAT_0069c998 == 0) {
                FUN_0043cc80();
            }
            else {
                FUN_00443f30();
            }
        }
        else {
            if (DAT_0066d1a4 == 1) {
                DAT_00645d02 = 0;
                DAT_00589fdc = 0;
                FUN_0046a170();
            }
            else {
                FUN_00518d50(0, 0);
            }
        }
        return;
    default:
        if (DAT_00645d02 == 7 && FUN_00442a60(player_team, active_control - 3) == 0) {
            LoadStringA(app_instance, 0x2404, (int)title_buffer, 0xff);
            _f.local_ec = (int)title_buffer;
            LoadStringA(app_instance, 0x3b33, (int)text_buffer, 0xff);
            _f.local_f0 = (int)text_buffer;
            FUN_0044d760(main_window, _f.local_f0, _f.local_ec, 0);
            return;
        }
        restore_area(_f.local_d0 - 4, _f.local_d4 - 4, 0x48, 0x48);
        DAT_006973d8 = active_control - 3;
        DAT_006973d9 = *(char *)(DAT_006b6604 + DAT_006973d8 * 0x94);
        FUN_004428c0(1);
        show_area(_f.local_d0 - 4, _f.local_d4 - 4, 0x48, 0x48);
        return;
    case 0:
        ;
    }
}
