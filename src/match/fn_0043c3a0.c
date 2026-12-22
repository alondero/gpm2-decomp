// MATCH: exact
// Oracle function at virtual address 0x0043c3a0.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#include <windows.h>
#undef rand
#include "team.h"

extern unsigned char DAT_005c80e0;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f2a4;
extern unsigned char DAT_0069f9ad;
extern unsigned char DAT_006a16a3;
extern unsigned char DAT_006a338d;
extern unsigned char DAT_006a338e;
extern unsigned char DAT_006a338f;
extern unsigned char DAT_006a3390;
extern unsigned char DAT_006a3393;
extern unsigned char DAT_006a5efb;
extern unsigned char DAT_006a7be5;
extern unsigned char DAT_006a7be6;
extern unsigned char DAT_006a7be7;
extern unsigned char DAT_006a7be8;
extern unsigned char DAT_006a7beb;
extern unsigned char DAT_006adb2b;
extern unsigned char DAT_006b2e40;
extern unsigned char DAT_00716256;
extern unsigned char DAT_007180f0;
extern unsigned int _DAT_0069f4ec;
int FUN_0040d760(void);
int FUN_00430f10(void);
int FUN_0043cad0(void);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_00444910(void);
int FUN_00447820(void);
int FUN_00447990(void);
int FUN_00447bd0(void);
int FUN_00447d40(void);
int FUN_004724d0(void);
int FUN_004f1b80(void);
int rand();

void FUN_0043c3a0(void)
{
    struct frame {
        int countdown;
        int row;
        int result;
        int values [11];
    } f;

    f.row = 0;
    f.values[0] = 10;
    f.values[1] = 10;
    f.values[2] = 7;
    f.values[3] = 7;
    f.values[4] = 4;
    f.values[5] = 4;
    f.values[6] = 2;
    f.values[7] = 2;
    f.values[8] = 1;
    f.values[9] = 1;
    if (teams[f.row].field_774 == 1) {
        DAT_0069eb3b = 0;
        DAT_006a16a3 = 1;
    }
    else if (teams[f.row].field_774 == 3) {
        DAT_0069eb3b = 0;
        DAT_006a5efb = 1;
        f.result = FUN_004417d0(8, 0);
        if (f.result != 0) {
            f.result = f.result - 1;
            for (f.values[10] = 0; f.values[10] < 5; f.values[10] = f.values[10] + 1) {
                (&DAT_006adb2b)[f.values[10] + f.result * 0xae] = 4;
            }
        }
        f.result = FUN_004417d0(8, 1);
        if (f.result != 0) {
            f.result = f.result - 1;
            for (f.values[10] = 0; f.values[10] < 5; f.values[10] = f.values[10] + 1) {
                (&DAT_006adb2b)[f.values[10] + f.result * 0xae] = 4;
            }
        }
    }
    else if (teams[f.row].field_774 == 4) {
        DAT_0069eb3b = 0;
        DAT_006a3393 = 1;
        DAT_006a338d = 0;
        DAT_006a3390 = DAT_0069f9ad;
        DAT_006a338e = 0x10;
        DAT_006a338f = 3;
    }
    else if (teams[f.row].field_774 == 5) {
        DAT_0069eb3b = 0;
        DAT_006a7beb = 1;
        DAT_006a7be5 = 0;
        DAT_006a7be8 = DAT_006a7be5;
        DAT_006a7be6 = 0x10;
        DAT_006a7be7 = 3;
    }
    FUN_00444910();
    FUN_00430f10();
    if (teams[f.row].field_774 != 0) {
        teams[f.row].difficulty = DAT_00716256;
    }
    for (; f.row < 0xd; f.row = f.row + 1) {
        *(unsigned short *)(&DAT_005c80e0 + f.row * 2) = 0;
        if (teams[f.row].difficulty == 0) {
            teams[f.row].cash = 20000000;
        }
        else {
            teams[f.row].cash =
                f.values[teams[f.row].quality] * 1000000;
            teams[f.row].cash =
                (100 - (unsigned int)teams[f.row].difficulty * 10) *
                teams[f.row].cash;
            teams[f.row].cash =
                (unsigned int)teams[f.row].cash / 100;
        }
        teams[f.row].field_9dc = (unsigned int)teams[f.row].cash >> 2;
        teams[f.row].cash_last_race =
            teams[f.row].cash;
        teams[f.row].cash_last_season =
            teams[f.row].cash;
        teams[f.row].loan_rate = 10;
        if (teams[f.row].control == 1) {
            teams[f.row].security_adviser = 5;
            teams[f.row].field_015 = 10;
            teams[f.row].parts_supplier = 4;
        }
    }
    if (DAT_0069f2a4 == 1) {
        _DAT_0069f4ec = 20000000;
    }
    else if (DAT_0069f2a4 == 5) {
        _DAT_0069f4ec = 50000000;
    }
    else if (DAT_0069f2a4 == 2) {
        for (f.row = 0; f.row < 9; f.row = f.row + 1) {
            teams[0].line_progress[f.row] = 10;
        }
    }
    if (DAT_0069f2a4 == 1) {
        f.countdown = -1;
        do {
            f.countdown = f.countdown + 1;
        } while (*(short *)(&DAT_006b2e40 + f.countdown * 0x1a) != 0);
        teams[0].sponsor_interest[f.countdown] = 31000;
        for (f.row = 0; f.row < 0x1e; f.row = f.row + 1) {
            if (*(int *)(&DAT_007180f0 + f.row * 4) == 0) {
                teams[0].sponsor[f.row] = (unsigned char)f.countdown;
                teams[0].sponsor_value[f.row] = 1000000;
                teams[0].sponsor_races_left[f.row] = 0x11;
                teams[0].sponsor_races[f.row] = 0x11;
                teams[0].field_2c2[f.row] = 0;
            }
        }
    }
    FUN_0040d760();
    FUN_004f1b80();
    FUN_0043cad0();
    FUN_00447820();
    FUN_00447990();
    FUN_00447bd0();
    FUN_00447d40();
    FUN_004724d0();
    f.countdown = (rand() * 3) / 0x7fff;
    for (f.row = 0; f.row < 0x1a; f.row++) {
        if ((*(short *)(&DAT_006b2e40 + f.row * 0x1a) == 4) && (f.countdown-- == 0)) {
            for (f.countdown = 0; f.countdown < 0xe; f.countdown++) {
                if (teams[f.countdown].control == 1) {
                    teams[f.countdown].sponsor_interest[f.row] = 1;
                }
            }
            return;
        }
    }
}
