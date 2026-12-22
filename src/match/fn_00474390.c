// MATCH: exact
// Oracle function at virtual address 0x00474390.

#define WIN32_LEAN_AND_MEAN
#define atol atol_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef atol
#undef sprintf
#include "team.h"

extern int DAT_0069c994;
extern char DAT_0069f4e0;
extern char DAT_006b3d28;
extern char text_buffer;
extern short player_team;
extern char DAT_006dd500;
extern char title_buffer;
extern int main_window;
extern int app_instance;
extern int panel_control;
int FUN_00406770(unsigned char param_1);
int FUN_00406e20(unsigned char param_1);
int FUN_0040d630(int param_1);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0044ead0(unsigned int param_1);
int FUN_00473450(void);
int FUN_00473900(char param_1);
int book_payment(unsigned int param_1, int param_2, int param_3);
int FUN_00475610(void);
char *FUN_004a6370(int param_1);
char *FUN_004a63b0(int param_1);
unsigned int FUN_004de2e0(int param_1, unsigned int param_2, unsigned short param_3);
int atol();
int sprintf();

void FUN_00474390(void)
{
    struct {
        int c124;
        int c120;
        int c11c;
        int c118;
        int c114;
        int c110;
        int c10c;
        int c108;
        int c104;
        int c100;
        int cfc;
        int cf8;
        int cf4;
        int cf0;
        int cec;
        int ce8;
        int ce4;
        int ce0;
        int cdc;
        int avail;
        unsigned short result;
        unsigned short result_pad;
        char local_d4[200];
        int local_c;
        unsigned int local_8;
    } s;

    s.local_8 = atol((char *)&DAT_006dd500 + 0x64);
    if (panel_control < 2) {
        if (panel_control == 1) {
            if (DAT_0069c994 == 0) {
                if (s.local_8 == 0) {
                    LoadStringA(app_instance, 0x2264, &title_buffer, 0xff);
                    s.cdc = (int)&title_buffer;
                    LoadStringA(app_instance, 0x2263, &text_buffer, 0xff);
                    s.ce0 = (int)&text_buffer;
                    FUN_0044d760(main_window, (char *)s.ce0, (char *)s.cdc, 0);
                    return;
                }
                if ((0 < (int)(teams[player_team].loan_remaining - s.local_8)) &&
                    ((int)(teams[player_team].loan_remaining - s.local_8) < 1000)) {
                    LoadStringA(app_instance, 0x2264, &title_buffer, 0xff);
                    s.ce4 = (int)&title_buffer;
                    LoadStringA(app_instance, 0x2398, &text_buffer, 0xff);
                    s.ce8 = (int)&text_buffer;
                    FUN_0044d760(main_window, (char *)s.ce8, (char *)s.ce4, 0);
                    return;
                }
                DAT_006b3d28 = 1;
                if (teams[player_team].cash < s.local_8) {
                    s.local_8 = teams[player_team].cash;
                }
                if (teams[player_team].loan < s.local_8) {
                    s.local_8 = teams[player_team].loan;
                }
                if (teams[player_team].loan_remaining < (int)s.local_8) {
                    s.local_8 = teams[player_team].loan;
                }
                s.local_c = teams[player_team].loan_remaining;
                teams[player_team].loan_repay = s.local_8;
                *(unsigned int *)(&DAT_0069f4e0 + player_team * 0xe78) =
                    *(unsigned int *)(&DAT_0069f4e0 + player_team * 0xe78) - s.local_8;
                FUN_00473900(1);
                if (0 < teams[player_team].loan_remaining) {
                    LoadStringA(app_instance, 0x2266, &text_buffer, 0xff);
                    s.cec = (int)&text_buffer;
                    sprintf(s.local_d4, (char *)s.cec, FUN_004a6370(teams[player_team].loan_remaining),
                        teams[player_team].loan_races_left,
                        FUN_004a63b0(teams[player_team].loan_instalment));
                }
                else {
                    LoadStringA(app_instance, 0x2265, &text_buffer, 0xff);
                    s.cf0 = (int)&text_buffer;
                    sprintf(s.local_d4, (char *)s.cf0, FUN_004a6370(s.local_c));
                }
                LoadStringA(app_instance, 0x2264, &title_buffer, 0xff);
                s.cf4 = (int)&title_buffer;
                s.result = FUN_0044d760(main_window, s.local_d4, (char *)s.cf4, 4);
                if (s.result == 7) {
                    FUN_00406e20(0);
                    teams[player_team].loan_borrow = s.local_8;
                    *(unsigned int *)(&DAT_0069f4e0 + player_team * 0xe78) =
                        *(unsigned int *)(&DAT_0069f4e0 + player_team * 0xe78) + s.local_8;
                    FUN_00473900(0);
                    return;
                }
                FUN_00406e20(0);
                book_payment((int)player_team, 0x19, s.local_8);
                FUN_0044ead0(0);
                LoadStringA(app_instance, 0x2264, &title_buffer, 0xff);
                s.cf8 = (int)&title_buffer;
                LoadStringA(app_instance, 0x2267, &text_buffer, 0xff);
                s.cfc = (int)&text_buffer;
                FUN_0044d760(main_window, (char *)s.cfc, (char *)s.cf8, 0);
                FUN_004de2e0((int)player_team, 0, 5, 0x15,
                    teams[player_team].loan_repay,
                    teams[player_team].loan_remaining,
                    teams[player_team].loan_instalment,
                    teams[player_team].loan_races_left, 0xffffffff);
            }
            else {
                s.avail = FUN_00475610();
                if (s.local_8 == 0) {
                    LoadStringA(app_instance, 0x2264, &title_buffer, 0xff);
                    s.c100 = (int)&title_buffer;
                    LoadStringA(app_instance, 0x2268, &text_buffer, 0xff);
                    s.c104 = (int)&text_buffer;
                    FUN_0044d760(main_window, (char *)s.c104, (char *)s.c100, 0);
                    return;
                }
                if ((int)s.local_8 % 1000 != 0) {
                    LoadStringA(app_instance, 0x2264, &title_buffer, 0xff);
                    s.c108 = (int)&title_buffer;
                    LoadStringA(app_instance, 0x2269, &text_buffer, 0xff);
                    s.c10c = (int)&text_buffer;
                    FUN_0044d760(main_window, (char *)s.c10c, (char *)s.c108, 0);
                    return;
                }
                if (s.avail < s.local_8) {
                    s.local_8 = s.avail;
                    LoadStringA(app_instance, 0x2264, &title_buffer, 0xff);
                    s.c110 = (int)&title_buffer;
                    LoadStringA(app_instance, 0x226a, &text_buffer, 0xff);
                    s.c114 = (int)&text_buffer;
                    FUN_0044d760(main_window, (char *)s.c114, (char *)s.c110, 0);
                    FUN_00406770(0);
                    return;
                }
                DAT_006b3d28 = 1;
                teams[player_team].loan_borrow = s.local_8;
                *(unsigned int *)(&DAT_0069f4e0 + player_team * 0xe78) =
                    *(unsigned int *)(&DAT_0069f4e0 + player_team * 0xe78) + s.local_8;
                FUN_00473900(0);
                LoadStringA(app_instance, 0x226b, &text_buffer, 0xff);
                s.c118 = (int)&text_buffer;
                sprintf(s.local_d4, (char *)s.c118, FUN_004a6370(teams[player_team].loan_remaining),
                    teams[player_team].loan_races_left,
                    FUN_004a63b0(teams[player_team].loan_instalment));
                LoadStringA(app_instance, 0x2264, &title_buffer, 0xff);
                s.c11c = (int)&title_buffer;
                s.result = FUN_0044d760(main_window, s.local_d4, (char *)s.c11c, 4);
                if (s.result == 7) {
                    teams[player_team].loan_repay = s.local_8;
                    *(unsigned int *)(&DAT_0069f4e0 + player_team * 0xe78) =
                        *(unsigned int *)(&DAT_0069f4e0 + player_team * 0xe78) - s.local_8;
                    FUN_00473900(1);
                    return;
                }
                FUN_00406e20(0);
                book_payment((int)player_team, 6, s.local_8);
                FUN_0044ead0(0);
                LoadStringA(app_instance, 0x2264, &title_buffer, 0xff);
                s.c120 = (int)&title_buffer;
                LoadStringA(app_instance, 0x2267, &text_buffer, 0xff);
                s.c124 = (int)&text_buffer;
                FUN_0044d760(main_window, (char *)s.c124, (char *)s.c120, 0);
                FUN_004de2e0((int)player_team, 0, 5, 0x14,
                    teams[player_team].loan_borrow,
                    teams[player_team].loan_remaining,
                    teams[player_team].loan_races_left,
                    teams[player_team].loan_instalment, 0xffffffff);
            }
            FUN_00473450();
            show_area(0x14, 0x14, 0xf0, 0xf9);
            FUN_0040d630(1);
        }
        else {
            FUN_00406e20(0);
        }
    }
}
