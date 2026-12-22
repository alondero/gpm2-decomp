// MATCH: exact
// Oracle function at virtual address 0x004bc6b0.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#define qsort qsort_hidden
#define rand rand_hidden
#include <windows.h>
#undef memset
#undef qsort
#undef rand
#include "driver.h"
#include "staff.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int unused_11;
extern int unused_12;
extern int unused_13;
extern int unused_14;
extern int unused_15;
extern int unused_16;
extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern unsigned int DAT_0057b2e6;
extern unsigned int DAT_0057b2ee;
extern unsigned char DAT_0069cf0c;
extern char DAT_0069d241;
extern unsigned char DAT_0069d242;
extern unsigned char DAT_0069d248;
extern unsigned char DAT_0069d24c;
extern unsigned char DAT_0069d24e;
extern unsigned char DAT_0069d250;
extern unsigned char DAT_0069d252;
extern unsigned char DAT_0069d27c;
extern unsigned char DAT_0069defc;
extern short DAT_0069eb24;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb35;
extern unsigned char DAT_0069eb37;
extern unsigned char DAT_0069eb38;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069eee4;
extern unsigned char DAT_0069ef18;
extern unsigned char DAT_0069ef4c;
extern unsigned char DAT_0069ef80;
extern unsigned char DAT_0069efe4;
extern unsigned char DAT_0069f018;
extern unsigned char DAT_0069f04c;
extern unsigned char DAT_0069f2a2;
extern unsigned char DAT_0069f2a3;
extern unsigned char DAT_0069f2a6;
extern unsigned char DAT_0069f2a7;
extern unsigned char DAT_0069f2a8;
extern unsigned char DAT_0069f2b0;
extern unsigned char DAT_0069f3e2;
extern unsigned char DAT_0069f61c;
extern char DAT_006ac4e1;
extern unsigned char DAT_006ac4e2;
extern unsigned char DAT_006ac4e8;
extern unsigned char DAT_006ac4ec;
extern unsigned char DAT_006ac4ee;
extern unsigned char DAT_006ac4f0;
extern unsigned char DAT_006ac4f2;
extern unsigned char DAT_006ac4f8;
extern unsigned char DAT_006ac51a;
extern char DAT_006ad151;
extern unsigned char DAT_006ad152;
extern unsigned char DAT_006ad158;
extern unsigned char DAT_006ad15c;
extern unsigned char DAT_006ad15e;
extern unsigned char DAT_006ad160;
extern unsigned char DAT_006ad162;
extern unsigned char DAT_006ad168;
extern unsigned char DAT_006ad18a;
extern unsigned char DAT_006adb1e;
extern unsigned char DAT_006adb20;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb2a;
extern unsigned char DAT_006adb2b;
extern unsigned char DAT_006adb2c;
extern unsigned char DAT_006adb2d;
extern unsigned char DAT_006adb2e;
extern unsigned char DAT_006adb2f;
extern unsigned char DAT_006adb32;
extern unsigned char DAT_006adb34;
extern unsigned char DAT_006adb3c;
extern unsigned char DAT_006adb51;
extern unsigned char DAT_006adb52;
extern unsigned char DAT_006adb53;
extern unsigned char DAT_006adb57;
extern unsigned char DAT_006adb58;
extern unsigned char DAT_006adb5a;
extern unsigned char DAT_006adb80;
extern unsigned char DAT_006adb82;
extern unsigned char DAT_006adb8e;
extern unsigned char DAT_006b2e40;
extern char DAT_006b3d31;
extern unsigned char DAT_006b3d32;
extern unsigned char DAT_006b3d38;
extern unsigned char DAT_006b3d3c;
extern unsigned char DAT_006b3d3e;
extern unsigned char DAT_006b3d40;
extern unsigned char DAT_006b3d42;
extern unsigned char DAT_006b3d48;
extern unsigned char DAT_006b3d6a;
extern unsigned int DAT_006b7428;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_00715f80;
extern short DAT_00716120;
extern unsigned char DAT_00716132;
extern unsigned char DAT_007161aa;
extern unsigned char DAT_007161d2;
extern unsigned char DAT_00716260;
extern char DAT_00716290;
extern short _DAT_00716256;
unsigned int FUN_00411200(int param_1, int param_2, unsigned int param_3);
unsigned int FUN_00411260(int param_1, unsigned int param_2);
unsigned int FUN_004112b0(int param_1, unsigned int param_2);
int FUN_004197a0(void);
int FUN_00427330(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6, unsigned int param_7);
int FUN_00430cf0(void);
int FUN_00431000(void);
int FUN_00441650(int param_1);
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);
int FUN_00441770(int param_1);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_00456dc0(int param_1, int param_2, unsigned int param_3, unsigned char param_4, int param_5);
int FUN_00475390(unsigned int param_1, int param_2, int param_3);
int FUN_004ab680(void);
unsigned int FUN_004bf7b0(int param_1, int param_2);
int FUN_004c0fd0(int param_1, int param_2);
int FUN_004c3c40(unsigned char param_1, unsigned char param_2, unsigned char param_3);
unsigned char * FUN_004c9950(int param_1, int param_2);
int FUN_004c9e00(void);
int FUN_004cba90(int param_1, unsigned int param_2, unsigned int param_3, char *param_4, unsigned int param_5 );
int FUN_004cc8c0(int param_1, int param_2);
int FUN_004d1de0(unsigned int param_1, int param_2);
int FUN_004e5330(int param_1);
int FUN_004e59b0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_004f1b80(void);
unsigned int FUN_00511610();
int memset();
int qsort();
int rand();

void FUN_004bc6b0(void)
{
    struct frame {
        int temp_1e8;
        char *local_string2;
        char *local_string1;
        int temp_1dc;
        int temp_1d8;
        int temp_1d4;
        int temp_1d0;
        int temp_1cc;
        int temp_1c8;
        int temp_1c4;
        int temp_1c0;
        int temp_1bc;
        int temp_1b8;
        int temp_1b4;
        int temp_1b0;
        int temp_1ac;
        int local_1ac [16];
        int local_16c;
        int local_168;
        int local_164 [14][3];
        unsigned int local_bc;
        int local_b8;
        unsigned int local_b4;
        unsigned char abStack_b0 [80];
        int local_60;
        unsigned int local_5c;
        int local_58;
        int local_54;
        unsigned int local_50 [17];
        int local_c;
        int local_8;
    } f;

    f.local_50[0] = 0;
    f.local_50[1] = 0;
    f.local_50[2] = 1;
    f.local_50[3] = 1;
    f.local_50[4] = 2;
    f.local_50[5] = 2;
    f.local_50[6] = 3;
    f.local_50[7] = 3;
    f.local_50[8] = 4;
    f.local_50[9] = 4;
    f.local_50[10] = 5;
    f.local_50[0xb] = 6;
    f.local_50[0xc] = 6;
    f.local_50[0xd] = 7;
    f.local_50[0xe] = 8;
    f.local_50[0xf] = 9;
    for (f.local_54 = 0; f.local_54 < 0x4e; f.local_54 = f.local_54 + 1) {
        if (drivers[f.local_54].position == 0) {
            (&DAT_007161aa)[DAT_006adb1e] = drivers[f.local_54].id;
            (&DAT_007161d2)[DAT_006adb1e] =
                teams[(unsigned int)drivers[f.local_54].team].name;
            FUN_004112b0(DAT_006adb1e, drivers[f.local_54].season_points);
        }
        if (((f.local_54 < 0xd) && (teams[f.local_54].position == 0)) &&
            (teams[f.local_54].control != 2)) {
            (&DAT_00716132)[DAT_006adb1e] = teams[f.local_54].name;
            FUN_00411260(DAT_006adb1e, teams[f.local_54].points);
        }
    }
    for (f.local_b8 = 0; f.local_b8 < 0xe; f.local_b8 = f.local_b8 + 1) {
        if (teams[f.local_b8].control == 1) {
            FUN_004e5330(f.local_b8);
        }
    }
    f.local_58 = FUN_004ab680();
    if ((2 < f.local_58) && ((rand() * 2) / 0x7fff == 0)) {
        memset(f.local_164, 0, 0xa8);
        for (f.local_b8 = 0; f.local_b8 < 0x4e; f.local_b8 = f.local_b8 + 1) {
            if (f.local_164[(unsigned int)drivers[f.local_b8].team]
                [(unsigned int)drivers[f.local_b8].seat] == 0) {
                f.local_164[(unsigned int)drivers[f.local_b8].team]
                    [(unsigned int)drivers[f.local_b8].seat] = 1;
            }
            else {
                drivers[f.local_b8].team = 0xe;
            }
        }
        for (f.local_b8 = 0, f.local_54 = (rand() * f.local_58) / 0x7fff; f.local_b8 < 0xd; f.local_b8 = f.local_b8 + 1) {
            if (teams[f.local_b8].control == 2) {
                f.temp_1ac = f.local_54;
                --f.local_54;
                if (f.temp_1ac == 0) {
                    break;
                }
            }
        }
        if (f.local_b8 <= 0xd) {
            f.local_60 = f.local_b8;
            teams[f.local_b8].control = 0;
            FUN_004e59b0(0x23, f.local_b8, 0);
            FUN_004cc8c0(f.local_b8, f.local_b8);
            teams[f.local_b8].contracts[4].is_signed = 0;
            teams[f.local_b8].contracts[5].is_signed = 0;
            teams[f.local_b8].contracts[6].is_signed = 0;
            f.local_58 = FUN_00441650(f.local_b8);
            if (f.local_58 == 0xe) {
                for (f.local_58 = 0; f.local_58 < 0x20; f.local_58 = f.local_58 + 1) {
                    if (((char)designers[f.local_58].team == 14) ||
                        (teams[(char)designers[f.local_58].team].control == 2)) {
                        designers[f.local_58].team = (unsigned char)f.local_b8;
                        break;
                    }
                }
            }
            designers[f.local_58].contract_left = 2;
            designers[f.local_58].contract_length = (unsigned int)designers[f.local_58].contract_left;
            designers[f.local_58].ability = ((rand() * 2) / 0x7fff) + 1;
            designers[f.local_58].morale = 2;
            designers[f.local_58].field_3a = 0;
            designers[f.local_58].last_team = (unsigned char)f.local_b8;
            teams[f.local_b8].contracts[0].person = 0x20;
            f.local_58 = FUN_004416b0(f.local_b8);
            if (f.local_58 == 0xe) {
                for (f.local_58 = 0; f.local_58 < 0x20; f.local_58 = f.local_58 + 1) {
                    if (((char)engineers[f.local_58].team == 14) ||
                        (teams[(char)engineers[f.local_58].team].control == 2)) {
                        engineers[f.local_58].team = (unsigned char)f.local_b8;
                        break;
                    }
                }
            }
            engineers[f.local_58].contract_left = 2;
            engineers[f.local_58].contract_length = (unsigned int)engineers[f.local_58].contract_left;
            engineers[f.local_58].ability = ((rand() * 2) / 0x7fff) + 1;
            engineers[f.local_58].morale = 2;
            engineers[f.local_58].field_3a = 0;
            engineers[f.local_58].last_team = (unsigned char)f.local_b8;
            teams[f.local_b8].contracts[1].person = 0x20;
            f.local_58 = FUN_00441710(f.local_b8);
            if (f.local_58 == 0xe) {
                for (f.local_58 = 0; f.local_58 < 0x20; f.local_58 = f.local_58 + 1) {
                    if (((char)mechanics[f.local_58].team == 14) ||
                        (teams[(char)mechanics[f.local_58].team].control == 2)) {
                        mechanics[f.local_58].team = (unsigned char)f.local_b8;
                        break;
                    }
                }
            }
            mechanics[f.local_58].contract_left = 2;
            mechanics[f.local_58].contract_length = (unsigned int)mechanics[f.local_58].contract_left;
            mechanics[f.local_58].ability = ((rand() * 2) / 0x7fff) + 1;
            mechanics[f.local_58].morale = 2;
            mechanics[f.local_58].field_3a = 0;
            mechanics[f.local_58].last_team = (unsigned char)f.local_b8;
            teams[f.local_b8].contracts[2].person = 0x20;
            f.local_58 = FUN_00441770(f.local_b8);
            if (f.local_58 == 0xe) {
                for (f.local_58 = 0; f.local_58 < 0x20; f.local_58 = f.local_58 + 1) {
                    if (((char)commercial_managers[f.local_58].team == 14) ||
                        (teams[(char)commercial_managers[f.local_58].team].control == 2)) {
                        commercial_managers[f.local_58].team = (unsigned char)f.local_b8;
                        break;
                    }
                }
            }
            commercial_managers[f.local_58].contract_left = 2;
            commercial_managers[f.local_58].contract_length = (unsigned int)commercial_managers[f.local_58].contract_left;
            commercial_managers[f.local_58].ability = ((rand() * 2) / 0x7fff) + 1;
            commercial_managers[f.local_58].morale = 2;
            commercial_managers[f.local_58].field_3c = 0;
            commercial_managers[f.local_58].last_team = (unsigned char)f.local_b8;
            teams[f.local_b8].contracts[3].person = 0x20;
            teams[f.local_60].total_points = 0;
            teams[f.local_60].position = 0xf;
            teams[f.local_60].last_position = 0xf;
            teams[f.local_60].successive_wins = 0;
            teams[f.local_60].position = 0;
            teams[f.local_60].points = 0;
            for (f.local_58 = 0; f.local_58 < (int)(unsigned int)DAT_006adb1e; f.local_58 = f.local_58 + 1) {
                teams[f.local_60].history[f.local_58].position = 0xf;
                FUN_00411200(f.local_60, f.local_58, 0);
            }
        }
    }
    for (f.local_60 = 0; f.local_60 < _DAT_00716256 * 2 + 2; f.local_60 = f.local_60 + 1) {
        f.local_c = (rand() * 0x1a) / 0x7fff;
        f.local_b8 = (rand() * 0x1a) / 0x7fff;
        f.local_58 = *(short *)(&DAT_006b2e40 + f.local_c * 0x1a);
        *(unsigned short *)(&DAT_006b2e40 + f.local_c * 0x1a) =
            *(unsigned short *)(&DAT_006b2e40 + f.local_b8 * 0x1a);
        *(short *)(&DAT_006b2e40 + f.local_b8 * 0x1a) = f.local_58;
    }
    FUN_00431000();
    FUN_00430cf0();
    for (f.local_b8 = 0; f.local_b8 < 0xd; f.local_b8 = f.local_b8 + 1) {
        if (teams[f.local_b8].control == 2) {
            continue;
        }
        {
            teams[f.local_b8].field_772 = 0;
            f.local_58 = 0;
            if (teams[f.local_b8].position < 3) {
                f.local_58 = 1;
            }
            else if (0xc < teams[f.local_b8].position) {
                f.local_58 = -1;
            }
            else {
                f.local_60 = (rand() * 7) / 0x7fff;
                if (f.local_60 == 0) {
                    f.local_58 = -1;
                }
                else if (f.local_60 == 5) {
                    f.local_58 = 1;
                }
            }
            if (f.local_58 == 1) {
                if (((rand() * 2) / 0x7fff == 1) &&
                    (0 < (char)designers[FUN_00441650(f.local_b8)].ability)) {
                    f.temp_1b0 = FUN_00441650(f.local_b8);
                    --designers[f.temp_1b0].ability;
                }
                if (((rand() * 2) / 0x7fff == 1) &&
                    (0 < (char)mechanics[FUN_00441710(f.local_b8)].ability)) {
                    f.temp_1b4 = FUN_00441710(f.local_b8);
                    --mechanics[f.temp_1b4].ability;
                }
                if (((rand() * 2) / 0x7fff == 1) &&
                    (0 < (char)engineers[FUN_004416b0(f.local_b8)].ability)) {
                    f.temp_1b8 = FUN_004416b0(f.local_b8);
                    --engineers[f.temp_1b8].ability;
                }
                if (((rand() * 2) / 0x7fff == 1) &&
                    (0 < (char)commercial_managers[FUN_00441770(f.local_b8)].ability)) {
                    f.temp_1bc = FUN_00441770(f.local_b8);
                    --commercial_managers[f.temp_1bc].ability;
                }
            }
            else if (f.local_58 == -1) {
                if ((((rand() * 2) / 0x7fff == 1) &&
                    ((char)designers[FUN_00441650(f.local_b8)].ability < 9)) ||
                    (0x3b < designers[FUN_00441650(f.local_b8)].age)) {
                    f.temp_1c0 = FUN_00441650(f.local_b8);
                    ++designers[f.temp_1c0].ability;
                }
                if ((((rand() * 2) / 0x7fff == 1) &&
                    ((char)mechanics[FUN_00441710(f.local_b8)].ability < 9)) ||
                    (0x3b < mechanics[FUN_00441710(f.local_b8)].age)) {
                    f.temp_1c4 = FUN_00441710(f.local_b8);
                    ++mechanics[f.temp_1c4].ability;
                }
                if ((((rand() * 2) / 0x7fff == 1) &&
                    ((char)engineers[FUN_004416b0(f.local_b8)].ability < 9)) ||
                    (0x3b < engineers[FUN_004416b0(f.local_b8)].age)) {
                    f.temp_1c8 = FUN_004416b0(f.local_b8);
                    ++engineers[f.temp_1c8].ability;
                }
                if ((((rand() * 2) / 0x7fff == 1) &&
                    ((char)commercial_managers[FUN_00441770(f.local_b8)].ability < 9)) ||
                    (0x3b < commercial_managers[FUN_00441770(f.local_b8)].age)) {
                    f.temp_1cc = FUN_00441770(f.local_b8);
                    ++commercial_managers[f.temp_1cc].ability;
                }
            }
            if (((char)designers[FUN_00441650(f.local_b8)].ability < 9) &&
                (0x3b < designers[FUN_00441650(f.local_b8)].age)) {
                f.temp_1d0 = FUN_00441650(f.local_b8);
                ++designers[f.temp_1d0].ability;
            }
            if (((char)mechanics[FUN_00441710(f.local_b8)].ability < 9) &&
                (0x3b < mechanics[FUN_00441710(f.local_b8)].age)) {
                f.temp_1d4 = FUN_00441710(f.local_b8);
                ++mechanics[f.temp_1d4].ability;
            }
            if (((char)engineers[FUN_004416b0(f.local_b8)].ability < 9) &&
                (0x3b < engineers[FUN_004416b0(f.local_b8)].age)) {
                f.temp_1d8 = FUN_004416b0(f.local_b8);
                ++engineers[f.temp_1d8].ability;
            }
            if (((char)commercial_managers[FUN_00441770(f.local_b8)].ability < 9) &&
                (0x3b < commercial_managers[FUN_00441770(f.local_b8)].age)) {
                f.temp_1dc = FUN_00441770(f.local_b8);
                ++commercial_managers[f.temp_1dc].ability;
            }
            teams[f.local_b8].quality = teams[f.local_b8].quality * '\n';
            teams[f.local_b8].quality = teams[f.local_b8].quality + '\n';
            if (teams[f.local_b8].control == 2) {
                teams[f.local_b8].quality = teams[f.local_b8].quality + '2';
            }
            else {
                if (teams[f.local_b8].position < teams[f.local_b8].last_position) {
                    teams[f.local_b8].quality = teams[f.local_b8].quality - 5;
                }
                else if (teams[f.local_b8].last_position < teams[f.local_b8].position)
                {
                    teams[f.local_b8].quality = teams[f.local_b8].quality + 5;
                }
                if (teams[f.local_b8].position == 0) {
                    teams[f.local_b8].quality = teams[f.local_b8].quality - 5;
                }
            }
            if (teams[f.local_b8].position == 0) {
                FUN_00475390(f.local_b8, 0xb, designers[FUN_00441650(f.local_b8)].championship_bonus);
                FUN_00475390(f.local_b8, 0xc, engineers[FUN_004416b0(f.local_b8)].championship_bonus);
                FUN_00475390(f.local_b8, 0xd, mechanics[FUN_00441710(f.local_b8)].championship_bonus);
                FUN_00475390(f.local_b8, 0xe, drivers[FUN_004417d0(f.local_b8, 0) - 1].championship_bonus);
                FUN_00475390(f.local_b8, 0xe, drivers[FUN_004417d0(f.local_b8, 1) - 1].championship_bonus);
                f.local_8 = FUN_004417d0(f.local_b8, 2);
                if (f.local_8 != 0) {
                    FUN_00475390(f.local_b8, 0xe, drivers[f.local_8 - 1].championship_bonus);
                }
            }
            teams[f.local_b8].total_points =
                (teams[f.local_b8].total_points & 0xffff) +
                teams[f.local_b8].points;
            teams[f.local_b8].last_position = teams[f.local_b8].position;
            teams[f.local_b8].successive_wins = 0;
            teams[f.local_b8].position = 0;
            teams[f.local_b8].points = 0;
            f.local_58 = 0;
            for (f.local_bc = 0; (int)f.local_bc < 0x13; f.local_bc = f.local_bc + 1) {
                if (FUN_004bf7b0(f.local_b8, f.local_bc) == 1) {
                    f.local_58 = 1;
                }
            }
            if ((((DAT_006adb1e != 9) || (DAT_0069eb24 != 0)) && (f.local_58 != 0)) &&
                (teams[f.local_b8].control == 1)) {
                LoadStringA(DAT_006f7348, 0x1e8d, &DAT_006e8a00, 0xff);
                f.local_string1 = &DAT_006e8a00;
                LoadStringA(DAT_006f7348, 0x1e8c, &DAT_006dace0, 0xff);
                f.local_string2 = &DAT_006dace0;
                FUN_004cba90(f.local_b8, DAT_006e932c, f.local_string2, f.local_string1, 0);
            }
            for (f.local_bc = 0; (int)f.local_bc < 0x13; f.local_bc = f.local_bc + 1) {
                f.local_5c = FUN_004c9950(f.local_b8, f.local_bc);
                for (f.local_60 = 0; f.local_60 < 3; f.local_60 = f.local_60 + 1) {
                    f.local_58 = FUN_00456dc0(f.local_b8, f.local_60, f.local_bc, 0, 2);
                    if ((unsigned char)(&DAT_00715f80)[f.local_bc] - 1 == f.local_58) {
                        FUN_00456dc0(f.local_b8, f.local_60, f.local_bc, f.local_5c, 1);
                    }
                }
            }
            if ((DAT_006adb1e != 9) || (DAT_0069eb24 != 0)) {
                if (teams[f.local_b8].control == '') {
                    FUN_004c3c40(0x22, f.local_b8, 1, 0xffffffff);
                    if (DAT_0057b2ee != 0) {
                        if (DAT_0057b2e6 == 0) {
                            if (0 < f.local_b8) {
                                FUN_004d1de0(f.local_b8, f.local_b8);
                            }
                        }
                    }
                }
            }
        }
    }
    FUN_004c9e00();
    for (f.local_b8 = 0; f.local_b8 < 0xd; f.local_b8 = f.local_b8 + 1) {
        f.abStack_b0[f.local_b8 * 6] = (unsigned char)f.local_b8;
        *(unsigned int *)((int)&f.local_b4 + f.local_b8 * 6) = (unsigned int)teams[f.local_b8].quality;
    }
    qsort(&f.local_b4, 0xd, 6, (void *)FUN_00511610);
    for (f.local_b8 = 0; f.local_b8 < 0xd; f.local_b8 = f.local_b8 + 1) {
        teams[(unsigned int)f.abStack_b0[f.local_b8 * 6]].quality = (char)f.local_50[f.local_b8];
    }
    for (f.local_8 = 0; f.local_8 < 0x4e; f.local_8 = f.local_8 + 1) {
        if (((rand() << 2) / 0x7fff == 0) && ((char)drivers[f.local_8].stamina < 4)) {
            ++drivers[f.local_8].stamina;
        }
        if ((drivers[f.local_8].season_points != 0) &&
            ((char)drivers[f.local_8].quickness < 4)) {
            ++drivers[f.local_8].quickness;
        }
        if (drivers[f.local_8].seat == 0) {
            f.local_58 = FUN_004417d0(drivers[f.local_8].team, 1) - 1;
            if (((f.local_58 >= 0) &&
                (((char)drivers[f.local_58].quickness + 0) < (char)drivers[f.local_8].quickness)) &&
                ((char)drivers[f.local_58].quickness < 4)) {
                ++drivers[f.local_58].quickness;
            }
        }
        if (drivers[f.local_8].season_races >= 0xd) {
            if ((char)drivers[f.local_8].experience < 4) {
                ++drivers[f.local_8].experience;
            }
            else {
                f.local_16c = 0;
                f.local_168 = 0;
                f.local_58 = 0;
                do {
                    f.local_16c = (rand() * 0xc) / 0x7fff;
                    if ((char)(&DAT_006adb2b)[f.local_16c + f.local_8 * 0xae] < 4) {
                        ++(&DAT_006adb2b)[f.local_16c + f.local_8 * 0xae];

                        f.local_168 = 1;
                    }
                    else {
                        f.temp_1e8 = f.local_58;
                        ++f.local_58;
                        if (f.temp_1e8 >= 0x14) {
                            f.local_168 = 1;
                        }
                    }
                } while (f.local_168 == 0);
            }
        }
        if ((char)drivers[f.local_8].quickness * 2 + 0x1e <
            (int)(unsigned int)drivers[f.local_8].age) {
            if (0 < (char)drivers[f.local_8].quickness) {
                --drivers[f.local_8].quickness;
            }
            else {
                f.local_50[0x10] = (unsigned int)drivers[f.local_8].team;
                f.local_58 = FUN_004417d0(f.local_50[0x10], 2);
                if (f.local_58 != 0) {
                    f.local_58 = f.local_58 - 1;
                    f.local_bc = (unsigned int)drivers[f.local_8].seat;
                    drivers[f.local_8].team = 0xe;
                    if (f.local_bc == 0) {
                        f.local_c = FUN_004417d0(f.local_50[0x10], 1) - 1;
                        drivers[f.local_c].seat = 0;
                        drivers[f.local_58].seat = 1;
                    }
                    else if (f.local_bc == 1) {
                        drivers[f.local_58].seat = 1;
                    }
                    if (teams[f.local_50[0x10]].control == 0) {
                        FUN_004197a0();
                        DAT_006b7428 = DAT_006b7428 + 0x4e;
                        FUN_00427330(0x4e, f.local_50[0x10], 2,
                            55000 - (unsigned int)teams[f.local_50[0x10]].quality * 2000,
                            (unsigned int)DAT_0069cf0c, 500, 5000);
                    }
                    drivers[f.local_8].retired = 1;
                    FUN_004e59b0(0x1f, f.local_8, 0);
                }
            }
            if (0 < (char)drivers[f.local_8].reliability) {
                --drivers[f.local_8].reliability;
            }
            if (0 < (char)drivers[f.local_8].wet_weather) {
                --drivers[f.local_8].wet_weather;
            }
            if (0 < (char)drivers[f.local_8].luck) {
                --drivers[f.local_8].luck;
            }
            if (0 < (char)drivers[f.local_8].stamina) {
                --drivers[f.local_8].stamina;
            }
        }
        drivers[f.local_8].last_position = drivers[f.local_8].position;
        drivers[f.local_8].season_wins = 0;
        drivers[f.local_8].position = 0;
        drivers[f.local_8].last_season_points =
            drivers[f.local_8].season_points;
        drivers[f.local_8].season_points = 0;
        ++drivers[f.local_8].age;
        drivers[f.local_8].season_poles = 0;
        drivers[f.local_8].last_season_races = drivers[f.local_8].season_races;
        drivers[f.local_8].season_races = 0;
    }
    for (f.local_b8 = 0; f.local_b8 < 0x20; f.local_b8 = f.local_b8 + 1) {
        ++designers[f.local_b8].age;
        ++mechanics[f.local_b8].age;
        ++engineers[f.local_b8].age;
        ++commercial_managers[f.local_b8].age;
    }
    f.local_60 = ((int)DAT_00716120 & 3U) * 0xc;
    for (f.local_b8 = 0; f.local_b8 < (int)(unsigned int)DAT_0069cf0c; f.local_b8 = f.local_b8 + 1) {
        (&DAT_00716260)[f.local_b8] = (&DAT_00716260)[f.local_b8] + *(char *)(f.local_60 + (int)&DAT_00716290);
        f.local_60 = f.local_60 + 1;
    }
    if ((rand() * 10) / 0x7fff < 8) {
        FUN_004f1b80();
    }
    memset(f.local_1ac, 0, 0x40);
    for (f.local_b8 = 0; f.local_b8 < 0xd; f.local_b8 = f.local_b8 + 1) {
        if (f.local_1ac[teams[f.local_b8].engine] == 0) {
            ++(&DAT_0069defc)[(unsigned int)teams[f.local_b8].engine * 0x20];

            f.local_1ac[teams[f.local_b8].engine] = 1;
        }
    }
    for (f.local_b8 = 0; f.local_b8 < 0xd; f.local_b8 = f.local_b8 + 1) {
        if (teams[f.local_b8].field_007 <= 0) {
            if (teams[f.local_b8].engine_races_left < 0x10) {
                FUN_004c0fd0(f.local_b8, teams[f.local_b8].engine_races_left);
            }
            else if (teams[f.local_b8].control == 0) {
                if ((rand() * 10) / 0x7fff == 0) {
                    FUN_004c0fd0(f.local_b8, teams[f.local_b8].quality);
                }
                else {
                    FUN_004c0fd0(f.local_b8, teams[f.local_b8].engine);
                }
            }
        }
    }
    for (f.local_b8 = 0; f.local_b8 < 0x20; f.local_b8 = f.local_b8 + 1) {
        if ((char)designers[f.local_b8].team == '\r') {
            ++designers[f.local_b8].field_3a;
        }
        if ((char)engineers[f.local_b8].team == '\r') {
            ++engineers[f.local_b8].field_3a;
        }
        if ((char)mechanics[f.local_b8].team == '\r') {
            ++mechanics[f.local_b8].field_3a;
        }
        if ((char)commercial_managers[f.local_b8].team == '\r') {
            ++commercial_managers[f.local_b8].field_3c;
        }
    }
    if (DAT_0069eb24 == 0) {
        for (f.local_b8 = 0; f.local_b8 < 0xd; f.local_b8 = f.local_b8 + 1) {
            if (teams[f.local_b8].control == 1) {
                FUN_004e59b0(0x22, f.local_b8, 0);
            }
        }
    }
    ++DAT_006adb1e;
    ++DAT_00716120;
}
