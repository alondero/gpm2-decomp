// MATCH: exact
// Oracle function at virtual address 0x004f4190.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define atol atol_hidden
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#define strchr strchr_hidden
#include <windows.h>
#undef atoi
#undef atol
#undef sprintf
#undef strcat
#undef strchr
#include "team.h"

extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_006be750;
extern unsigned char text_buffer;
extern short player_team;
extern char DAT_006dd500;
extern unsigned char title_buffer;
extern int main_window;
extern int app_instance;
extern char DAT_0071b30c;
int FUN_00406e20(int param_1);
unsigned int change_cash(int param_1, int param_2);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0044ead0(int a1);
char *FUN_004a6370(int param_1);
unsigned int FUN_004de2e0(int param_1, unsigned int param_2, unsigned short param_3);
unsigned int FUN_004f09e0(unsigned int param_1, unsigned int param_2, int param_3);
unsigned int FUN_004f1dc0(unsigned int param_1, int param_2, unsigned int param_3);
unsigned int FUN_004f2010(int param_1, int param_2);
int FUN_00504890(int param_1, int param_2, int param_3, int param_4);
int atoi();
int atol();
int sprintf();
int strcat();
int strchr();

void FUN_004f4190(void)
{
#pragma pack(push, 1)
    struct {
        int ccccc;
        int cccc;
        int cc;
        int ss;
        int ff;
        unsigned int uVar3;
        int iVar1;
        char local_138 [300];
        int local_c;
        unsigned int local_8;
    } _f;
#pragma pack(pop)

    _f.local_c = 0;
    _f.iVar1 = atoi(&DAT_006dd500 + 0xc8);
    if (FUN_004f09e0((int)player_team, DAT_0069c998, _f.iVar1) != 0) {
        if (teams[DAT_0069c994].parts_supplier != 5) {
            _f.local_c = (unsigned int)teams[DAT_0069c994].parts_races_left *
                teams[DAT_0069c994].parts_cost;
        }
        _f.local_8 = FUN_004f2010(DAT_0069c998, _f.iVar1);
        _f.uVar3 = atol(&DAT_006dd500 + 0xfa);
        LoadStringA(app_instance, 0x270d, &text_buffer, 0xff);
        _f.ff = (int)&text_buffer;
        sprintf(_f.local_138, _f.ff, _f.iVar1, FUN_004a6370(_f.uVar3));
        if (((teams[player_team].parts_supplier != 5) && (_f.local_c != 0)) &&
            (0 < teams[player_team].parts_races_left)) {
            strcat(_f.local_138, &DAT_0071b30c);
            LoadStringA(app_instance, 0x2711, &text_buffer, 0xff);
            _f.ss = (int)&text_buffer;
            sprintf((char *)strchr(_f.local_138, 0), _f.ss, FUN_004a6370(_f.local_c),
                (int)(&DAT_006be750 +
                (unsigned int)teams[DAT_0069c994].parts_supplier * 0x24));
        }
        _f.local_8 = FUN_004f1dc0(_f.local_8, (int)teams[player_team].parts_haggle, 100);
        if (0 + _f.uVar3 >= _f.local_8) {
            LoadStringA(app_instance, 0x2221, &title_buffer, 0xff);
            _f.cc = (int)&title_buffer;
            if (FUN_0044d760(main_window, _f.local_138, _f.cc, 1) == 1) {
                if (_f.local_c != 0) {
                    change_cash((int)player_team, -_f.local_c);
                }
                teams[player_team].parts_races = (char)_f.iVar1;
                teams[player_team].parts_races_left = teams[player_team].parts_races;
                teams[player_team].parts_supplier = (char)DAT_0069c998;
                teams[player_team].parts_cost = _f.uVar3;
                FUN_004de2e0((int)player_team, 0, 0xe, 5, teams[player_team].parts_supplier, 0xffffffff);
                FUN_00504890((int)player_team, 3, DAT_0069c998, _f.iVar1);
                FUN_00406e20(0);
                FUN_0044ead0(0);
            }
        }
        else {
            LoadStringA(app_instance, 0x2221, &title_buffer, 0xff);
            _f.cccc = (int)&title_buffer;
            LoadStringA(app_instance, 0x3aa8, &text_buffer, 0xff);
            _f.ccccc = (int)&text_buffer;
            FUN_0044d760(main_window, _f.ccccc, _f.cccc, 0);
        }
    }
}
