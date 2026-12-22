// MATCH: exact
// Oracle function at virtual address 0x00528120.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "car.h"
#include "driver.h"
#include "team.h"

extern char DAT_00638818;
extern char DAT_0063881a;
extern char DAT_0063881c;
extern short DAT_0064604a;
extern char DAT_00661140;
extern unsigned char DAT_0066e54b;
extern short DAT_006b1ca0;
extern short DAT_006b1ca2;
extern char DAT_006b1ca4;
extern short DAT_006b1cb2;
extern short DAT_006b1fac;
extern char DAT_006dace0;
extern int DAT_006f7348;
unsigned char * FUN_004087b0(int param_1);
int FUN_004b4010(int param_1, unsigned int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
unsigned int FUN_004c3230(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
int FUN_00528070(int param_1, int param_2, unsigned int param_3);
int sprintf();
int strcpy();

void FUN_00528120(void)
{
    struct frame {
        int tt;
        int gg;
        int ww;
        int jj;
        int mm;
        int pp;
        int local_e0;
        int local_dc;
        int local_d8;
        int bVar1;
        int local_d0;
        char local_cc[200];
    } f;

    f.bVar1 = 0;
    f.local_cc[0] = 0;
    f.local_dc = 0;
    for (; (f.local_dc < 0xe && (!f.bVar1)); f.local_dc = f.local_dc + 1) {
        if (teams[f.local_dc].control == 1) {
            f.local_e0 = 0;
            for (; (f.local_e0 < 3 && (!f.bVar1)); f.local_e0 = f.local_e0 + 1) {
                f.local_d0 = (int)teams[f.local_dc].race_driver[f.local_e0];
                if (0 <= f.local_d0) {
                    if (((cars[f.local_d0].field_5a8 == 0) &&
                        (cars[f.local_d0].grid_slot < 0x1e)) &&
                        ((&DAT_006b1cb2)[cars[f.local_d0].grid_slot * 0xd] == 2)) {
                        LoadStringA(DAT_006f7348, 0x2702, &DAT_006dace0, 0xff);
                        f.pp = (int)&DAT_006dace0;
                        sprintf(f.local_cc, f.pp, FUN_004087b0((int)cars[f.local_d0].driver));
                        cars[f.local_d0].field_5a8 = 1;
                        f.bVar1 = 1;
                    }
                    else if ((cars[f.local_d0].field_5aa <
                        cars[f.local_d0].grid_slot) &&
                        (cars[f.local_d0].field_5aa != 9999)) {
                        LoadStringA(DAT_006f7348, 0x2706, &DAT_006dace0, 0xff);
                        f.mm = (int)&DAT_006dace0;
                        sprintf(f.local_cc, f.mm, FUN_004087b0((int)cars[f.local_d0].driver));
                        f.bVar1 = 1;
                    }
                    else if ((cars[f.local_d0].grid_slot <
                        cars[f.local_d0].field_5aa) &&
                        (cars[f.local_d0].field_5aa != 9999)) {
                        LoadStringA(DAT_006f7348, 0x2705, &DAT_006dace0, 0xff);
                        f.jj = (int)&DAT_006dace0;
                        sprintf(f.local_cc, f.jj, FUN_004087b0((int)cars[f.local_d0].driver));
                        f.bVar1 = 1;
                    }
                    else {
                        if ((FUN_004c3230(0, (int)*(short *)(&DAT_00638818 + f.local_d0 * 0xe),
                            (int)*(short *)(&DAT_0063881a + f.local_d0 * 0xe),
                            (int)*(short *)(&DAT_0063881c + f.local_d0 * 0xe), 0,
                            (int)cars[f.local_d0].field_5b0,
                            (int)cars[f.local_d0].field_5b2,
                            (int)cars[f.local_d0].field_5b4) != 0) &&
                            (cars[f.local_d0].field_5b0 != 9999) &&
                            (0 < cars[f.local_d0].lap) &&
                            ((&DAT_0066e54b)
                            [((((unsigned int)cars[f.local_d0].lap) - 1) * 3) * 4 +
                            f.local_d0 * 0x438] == 1)) {
                            LoadStringA(DAT_006f7348, 0x2704, &DAT_006dace0, 0xff);
                            f.ww = (int)&DAT_006dace0;
                            sprintf(f.local_cc, f.ww, FUN_004087b0((int)cars[f.local_d0].driver));
                            f.bVar1 = 1;
                        }
                    }
                    if ((cars[f.local_d0].grid_slot < 0x1e) &&
                        ((&DAT_006b1cb2)[cars[f.local_d0].grid_slot * 0xd] != 0)) {
                        cars[f.local_d0].field_5aa =
                            cars[f.local_d0].grid_slot;
                        cars[f.local_d0].field_5b0 =
                            *(unsigned short *)(&DAT_00638818 + f.local_d0 * 0xe);
                        cars[f.local_d0].field_5b2 =
                            *(unsigned short *)(&DAT_0063881a + f.local_d0 * 0xe);
                        cars[f.local_d0].field_5b4 =
                            *(unsigned short *)(&DAT_0063881c + f.local_d0 * 0xe);
                    }
                }
            }
        }
    }
    if ((3 < DAT_006b1fac) && ((&DAT_006b1ca0)[0] != DAT_0064604a)) {
        LoadStringA(DAT_006f7348, 0x2707, &DAT_006dace0, 0xff);
        f.gg = (int)&DAT_006dace0;
        sprintf(f.local_cc, f.gg, FUN_004087b0((int)DAT_006b1ca2));
        DAT_0064604a = DAT_006b1ca0;
        f.bVar1 = 1;
        FUN_004b4010(0x49, 0, 9, (int)(char)drivers[DAT_006b1ca2].id, 0, 0, 0);
    }
    for (f.local_dc = 0; (f.local_dc < 0xe && (!f.bVar1)); f.local_dc = f.local_dc + 1) {
        if (teams[f.local_dc].control == 1) {
            f.local_e0 = 0;
            for (; (f.local_e0 < 3 && (!f.bVar1)); f.local_e0 = f.local_e0 + 1) {
                f.local_d0 = (int)teams[f.local_dc].race_driver[f.local_e0];
                if ((0 <= f.local_d0) &&
                    ((cars[f.local_d0].grid_slot < 0x1e &&
                    ((&DAT_006b1cb2)[cars[f.local_d0].grid_slot * 0xd] != 0)))) {
                    for (f.local_d8 = 0; f.local_d8 < cars[f.local_d0].grid_slot;
                        f.local_d8 = f.local_d8 + 1) {
                        if ((teams[*(short *)(&DAT_006b1ca4 + f.local_d8 * 0x1a)].control == 0) &&
                            (cars[f.local_d0].field_5b8[(&DAT_006b1ca0)[f.local_d8 * 0xd]] == 0)) {
                            cars[f.local_d0].field_5b8[(&DAT_006b1ca0)[f.local_d8 * 0xd]] = 1;
                            LoadStringA(DAT_006f7348, 0x2703, &DAT_006dace0, 0xff);
                            f.tt = (int)&DAT_006dace0;
                            sprintf(f.local_cc, f.tt, FUN_004087b0((int)(&DAT_006b1ca2)[f.local_d8 * 0xd]),
                                FUN_004087b0((int)cars[f.local_d0].driver));
                            f.bVar1 = 1;
                        }
                    }
                }
            }
        }
        else {
            break;
        }
    }
    if ((f.bVar1) && (f.local_cc[0] != 0)) {
        strcpy(&DAT_00661140, f.local_cc);
        FUN_00528070(f.local_d0, 0x1b, 0);
    }
}
