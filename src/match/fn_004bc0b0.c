// MATCH: exact
// Oracle function at virtual address 0x004bc0b0.

#include "driver.h"
#include "team.h"

extern unsigned int DAT_0057b2e6;
extern int DAT_0057b2ea;
extern unsigned int DAT_0057b2ee;
extern unsigned char DAT_0069f2a4;
extern unsigned char DAT_006adb1e;
extern unsigned char DAT_006adb2b;
extern unsigned char DAT_006adb4c;
int FUN_0042be60(void);
int FUN_00430cf0(void);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_004724d0(void);
int FUN_004bc6b0(void);
int FUN_004bedf0(void);
int FUN_004bf170(void);
int FUN_004c3c40(unsigned char param_1, unsigned char param_2, unsigned char param_3);
int FUN_004cbb90(unsigned char param_1, unsigned char param_2, unsigned char param_3);
int FUN_004d1630(void);
int rand();

void FUN_004bc0b0(void)
{
    int tt;
    int dd;
    int ww;
    int gg;
    int jj;
    int mm;
    int pp;

    for (dd = 0; dd < 0xd; dd = dd + 1) {
        if ((teams[dd].control == 1) &&
            ((((unsigned int)teams[dd].cash <= 0 || (DAT_006adb1e == '\n')) ||
            ((DAT_006adb1e == 2 && (DAT_0069f2a4 != 0)))))) {
            teams[dd].control = 5;
        }
    }
    for (dd = 0; dd < 0x4e; dd = dd + 1) {
        if (drivers[dd].field_30 == 1) {
            jj = (rand() * 3) / 0x7fff;
            switch (jj) {
            case 1:
                if (500000 < drivers[dd].field_2c) {
                    *(int *)(&DAT_006adb4c + dd * 0xae) =
                        *(int *)(&DAT_006adb4c + dd * 0xae) - 500000;
                }
                break;
            case 2:
                if (drivers[dd].field_2c < 3500000) {
                    *(int *)(&DAT_006adb4c + dd * 0xae) =
                        *(int *)(&DAT_006adb4c + dd * 0xae) + 500000;
                }
                break;
            }
        }
    }
    for (dd = 0; dd < 0x4e; dd = dd + 1) {
        if (drivers[dd].field_30 == 1) {
            jj = (rand() * 3) / 0x7fff;
            switch (jj) {
            case 1:
                if (500000 < drivers[dd].field_2c) {
                    *(int *)(&DAT_006adb4c + dd * 0xae) =
                        *(int *)(&DAT_006adb4c + dd * 0xae) - 500000;
                }
                break;
            case 2:
                if (drivers[dd].field_2c < 3500000) {
                    *(int *)(&DAT_006adb4c + dd * 0xae) =
                        *(int *)(&DAT_006adb4c + dd * 0xae) + 5000000;
                }
                break;
            }
        }
    }
    FUN_004c3c40(0x26, 0, 1, 1, 0xffffffff);
    if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) {
        for (dd = 1; dd < (DAT_0057b2ea + 0); dd = dd + 1) {
            if (teams[dd].control == 1) {
                FUN_004cbb90(0x26, dd, 1, 1, 0xffffffff);
            }
        }
    }
    FUN_004d1630();
    FUN_004bc6b0();
    FUN_00430cf0();
    FUN_0042be60();
    FUN_004bedf0();
    FUN_004724d0();
    FUN_004bf170();
    for (dd = 0; dd < 0xd; dd = dd + 1) {
        mm = FUN_004417d0(dd, pp);
        ww = (int)(char)drivers[mm].leadership;
        for (pp = 1; pp < 3; pp = pp + 1) {
            jj = FUN_004417d0(dd, pp);
            if (jj-- != 0) {
                for (gg = 0; gg < ww; gg = gg + 1) {
                    tt = (rand() * 0xc) / 0x7fff;
                    if ((char)(&DAT_006adb2b)[tt + jj * 0xae] < 4) {
                        ++(&DAT_006adb2b)[tt + jj * 0xae];
                    }
                }
            }
        }
    }
    for (dd = 0; dd < 0xd; dd = dd + 1) {
        if ((teams[dd].control == 1) &&
            (teams[dd].facility_state[5] == 2)) {
            teams[dd].field_afa =
                teams[dd].field_afa + 100;
            teams[dd].field_afc =
                teams[dd].field_afc + 0x3c;
        }
    }
    FUN_004c3c40(9, 0, 1, 1, 0xffffffff);
    if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) {
        for (dd = 1; dd < (DAT_0057b2ea + 0); dd = dd + 1) {
            if (teams[dd].control == 1) {
                FUN_004cbb90(9, dd, 1, 1, 0xffffffff);
            }
        }
    }
}
