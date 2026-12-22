// MATCH: exact
// Oracle function at virtual address 0x0050ffe0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "result.h"
#include "car.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_0;
extern unsigned char DAT_00651254;
extern unsigned char DAT_00651256;
extern unsigned char DAT_00651258;
extern unsigned char DAT_0065125a;
extern unsigned char DAT_0065125c;
int FUN_00522ca0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);

void FUN_0050ffe0(void)
{
    int kk;
    int nn;
    int qq;
    int aa;
    int tt;
    int dd;
    int ww[39];
    int gg[39];
    int jj;
    int mm[3];
    int pp[39];

    dd = 0;
    for (aa = 0; aa < 0x27; aa = aa + 1) {
        ww[aa] = aa;
        if ((cars[aa].status == 5) ||
            (cars[aa].status == 25)) {
            kk = 1;
        }
        else {
            kk = 0;
        }
        if (!kk) {
            gg[aa] = -3;
            pp[aa] = -3;
        }
        else {
            dd = dd + 1;
            gg[aa] =
                (0 + (*(short *)(&DAT_0065125a + aa * 0xe) * 1)) * 100 +
                (0 + (*(short *)(&DAT_00651256 + aa * 0xe) * 1)) * 360000 +
                (int)(*(short *)(&DAT_0065125c + aa * 0xe) * 1) / 100 +
                *(short *)(&DAT_00651258 + aa * 0xe) * 6000;
            gg[aa] =
                gg[aa] + cars[aa].position * 20000;
            pp[aa] = (int)*(short *)(&DAT_00651254 + aa * 0xe);
        }
    }
    for (aa = 0; aa < 0x26; aa = aa + 1) {
        for (qq = 0; qq < 0x26; qq = qq + 1) {
            if (pp[qq + 1] > pp[qq]) {
                tt = gg[qq + 1];
                gg[qq + 1] = gg[qq];
                gg[qq] = tt;
                jj = pp[qq + 1];
                pp[qq + 1] = pp[qq];
                pp[qq] = jj;
                jj = ww[qq + 1];
                ww[qq + 1] = ww[qq];
                ww[qq] = jj;
                continue;
            }
            if ((pp[qq + 1] == pp[qq]) &&
                (gg[qq + 1] < (gg[qq] + 0))) {
                tt = gg[qq + 1];
                gg[qq + 1] = gg[qq];
                gg[qq] = tt;
                jj = pp[qq + 1];
                pp[qq + 1] = pp[qq];
                pp[qq] = jj;
                jj = ww[qq + 1];
                ww[qq + 1] = ww[qq];
                ww[qq] = jj;
                continue;
            }
        }
    }
    jj = ww[0];
    cars[jj].race_hours = 2;
    cars[jj].race_minutes = 0;
    cars[jj].race_seconds = 0;
    cars[jj].race_fraction = 0;
    for (aa = 0; aa < dd; aa = aa + 1) {
        nn = ww[aa];
        if ((aa != 0) &&
            (cars[nn].lap ==
            cars[jj].lap)) {
            cars[nn].race_hours = 2;
            cars[nn].race_minutes = 0;
            cars[nn].race_seconds = 0;
            cars[nn].race_fraction = 0;
        }
        FUN_00522ca0(&race_finishers[0], nn, (int)cars[nn].race_hours,
            (int)cars[nn].race_minutes,
            (int)cars[nn].race_seconds,
            (int)cars[nn].race_fraction,
            cars[nn].lap);
    }
}
