// MATCH: exact
// Oracle function at virtual address 0x00429170.

#include "driver.h"
#include "team.h"

extern int DAT_0069c994;
extern int DAT_006b7414;
extern int DAT_006b7420;
extern int DAT_006b7424;
extern int DAT_006b7568;
extern int DAT_006b7578;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int DAT_006e8b04;
extern char DAT_006e9328;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int FUN_00406e20();
extern int driver_name();
extern int FUN_00413200();
extern int FUN_00425900();
extern int FUN_00429720();
extern int FUN_004297a0();
extern int FUN_00429910();
extern int FUN_0042b270();
extern int FUN_0044d760();
extern int book_payment();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_00429170(void)
{
#pragma pack(push, 1)
    struct {
        int local_18c;
        int local_188;
        int local_184;
        int local_180;
        int local_17c;
        int local_178;
        int local_174;
        int local_170;
        int local_16c;
        int local_168;
        char local_164[352];
        int local_4;
    } _f;
#pragma pack(pop)

    if (panel_control == 0) {
        if (FUN_00429720(DAT_006b7424) == 0) {
            FUN_004297a0();
            LoadStringA(app_instance, 0x220f, (int)text_buffer, 0xff);
            _f.local_170 = (int)text_buffer;
            sprintf((int)_f.local_164, _f.local_170, driver_name(DAT_006b7424));
            LoadStringA(app_instance, 0x1b6c, (int)title_buffer, 0xff);
            _f.local_174 = (int)title_buffer;
            FUN_0044d760(main_window, (int)_f.local_164, _f.local_174, 0);
            FUN_00406e20(4);
            FUN_00413200();
            return;
        }
        if ((unsigned int)teams[player_team].cash > DAT_006b7414) {
            FUN_00406e20(4);
            switch (DAT_006e9328) {
            case 4:
                book_payment(player_team, 0xb, DAT_006b7414);
                break;
            case 5:
                book_payment(player_team, 0xc, DAT_006b7414);
                break;
            case 6:
                book_payment(player_team, 0xd, DAT_006b7414);
                break;
            case 7:
                book_payment(player_team, 0xa, DAT_006b7414);
                break;
            case 8:
                if (DAT_006e8b04 != 0xe && drivers[DAT_0069c994].contract_races_left >= 8) {
                    DAT_006b7420 = 8;
                    DAT_006b7578 = DAT_0069c994;
                    FUN_00425900(0x48);
                    return;
                }
                book_payment(player_team, 0xe, DAT_006b7414);
                break;
            }
            (teams[player_team].field_772)++;
            FUN_00429910();
        }
        else {
            FUN_00406e20(0);
            LoadStringA(app_instance, 0x2264, (int)title_buffer, 0xff);
            _f.local_178 = (int)title_buffer;
            LoadStringA(app_instance, 0x2419, (int)text_buffer, 0xff);
            _f.local_17c = (int)text_buffer;
            FUN_0044d760(main_window, _f.local_17c, _f.local_178, 0);
        }
    }
    else {
        if (panel_control == 1) {
            if (DAT_006e8b04 != 0xe) {
                if (FUN_00429720(DAT_006b7424) == 0) {
                    FUN_00406e20(0);
                    return;
                }
                if (drivers[DAT_006b7568].contract_races_left == drivers[DAT_006b7424].contract_races_left) {
                    _f.local_16c = drivers[DAT_006b7568].team;
                    _f.local_4 = drivers[DAT_006b7568].seat;
                    _f.local_168 = FUN_0042b270(_f.local_16c, _f.local_4);
                    if ((unsigned int)teams[_f.local_16c].cash > _f.local_168) {
                        book_payment(_f.local_16c, 0xe, _f.local_168);
                        FUN_004297a0();
                        LoadStringA(app_instance, 0x220f, (int)text_buffer, 0xff);
                        _f.local_180 = (int)text_buffer;
                        sprintf((int)_f.local_164, _f.local_180, driver_name(DAT_006b7424));
                        LoadStringA(app_instance, 0x1b6c, (int)title_buffer, 0xff);
                        _f.local_184 = (int)title_buffer;
                        FUN_0044d760(main_window, (int)_f.local_164, _f.local_184, 0);
                    }
                    else {
                        LoadStringA(app_instance, 0x2264, (int)title_buffer, 0xff);
                        _f.local_188 = (int)title_buffer;
                        LoadStringA(app_instance, 0x2419, (int)text_buffer, 0xff);
                        _f.local_18c = (int)text_buffer;
                        FUN_0044d760(main_window, _f.local_18c, _f.local_188, 0);
                    }
                }
                else {
                    FUN_00406e20(4);
                    if (drivers[DAT_006b7568].contract_races_left > drivers[DAT_006b7424].contract_races_left) {
                        FUN_00425900(0x4a);
                    }
                    else {
                        FUN_00425900(0x49);
                    }
                    return;
                }
            }
            FUN_00406e20(0);
        }
        else {
            FUN_00406e20(0);
        }
    }
    if (panel_control != 2) {
        FUN_00413200();
    }
}
