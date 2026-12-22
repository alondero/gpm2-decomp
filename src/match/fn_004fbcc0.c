// MATCH: exact
// Oracle function at virtual address 0x004fbcc0.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef atoi
#undef sprintf
#include "car.h"
#include "chassis.h"
#include "team.h"

extern int DAT_0058a5f8;
extern int DAT_0058a5fc;
extern int DAT_00638ba8;
extern short DAT_00651596;
extern short DAT_0066d40a;
extern short DAT_0067d82c;
extern char DAT_00690a10;
extern char DAT_00692fac;
extern char DAT_0069ec0d;
extern char DAT_0069f628;
extern char DAT_0069f62a;
extern char DAT_0069f62c;
extern char DAT_006b47ae;
extern char DAT_006b47fa;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e8a00;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00713d40;
extern int DAT_0071760c;
extern int DAT_0071b33c;
extern char DAT_0071b628;
extern unsigned char *PTR_s_Electrical_System_0071d330;
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_0045c0a0(int param_1);
int FUN_00475390(unsigned int param_1, int param_2, int param_3);
int FUN_004875c0(void);
int FUN_00489aa0(unsigned int param_1, int param_2);
int FUN_00489dd0(unsigned int param_1, int param_2);
int FUN_004f7d80(int param_1, unsigned int param_2);
HCURSOR FUN_00509e50(LPCSTR param_1);
int FUN_0050c940(int param_1, short param_2);
unsigned int FUN_005115b0(unsigned int param_1, unsigned int param_2, int param_3);
int FUN_005235a0(void);
int atoi();
int sprintf();

void FUN_004fbcc0(void)
{
    struct {
        char *repair_caption;
        char *repair_body;
        char *none_caption;
        char *none_body;
        char *low_body;
        char *low_caption;
        char *high_body;
        char *high_caption;
        int car;
        int i;
        int best_index;
        int durability;
        int best;
        char text[200];
    } f;

    f.car = (int)DAT_006dc7e0;
    f.best = 0x65;
    f.durability = atoi(&DAT_00690a10 + 0x1c2);
    for (f.i = 0; f.i < 0x13; f.i = f.i + 1) {
        if (FUN_005115b0((int)DAT_006dc7e0, DAT_0058a5fc, f.i) != 0) {
            if (chassis[DAT_006dc7e0][DAT_0058a5fc].condition[f.i] < f.best) {
                f.best_index = f.i;
                f.best = chassis[DAT_006dc7e0][DAT_0058a5fc].condition[f.i];
            }
        }
    }
    if (f.durability > 100) {
        LoadStringA(DAT_006f7348, 0x68, &DAT_006e8a00, 0xff);
        f.high_caption = &DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x2734, &DAT_006dace0, 0xff);
        f.high_body = &DAT_006dace0;
        FUN_0044d760(DAT_006e932c, f.high_body, f.high_caption, 0);
        f.durability = 100;
    }
    else {
        if (f.durability < 3) {
            LoadStringA(DAT_006f7348, 0x68, &DAT_006e8a00, 0xff);
            f.low_caption = &DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x2746, &DAT_006dace0, 0xff);
            f.low_body = &DAT_006dace0;
            FUN_0044d760(DAT_006e932c, f.low_body, f.low_caption, 0);
            f.durability = 3;
        }
        else {
            if (f.best == 0) {
                LoadStringA(DAT_006f7348, 0x2736, &DAT_006dace0, 0xff);
                f.none_body = &DAT_006dace0;
                sprintf(f.text, f.none_body, (&PTR_s_Electrical_System_0071d330)[f.best_index]);
                LoadStringA(DAT_006f7348, 0x68, &DAT_006e8a00, 0xff);
                f.none_caption = &DAT_006e8a00;
                FUN_0044d760(DAT_006e932c, f.text, f.none_caption, 0);
                return;
            }
            else {
                if (f.durability > (f.best + 0)) {
                    LoadStringA(DAT_006f7348, 0x2735, &DAT_006dace0, 0xff);
                    f.repair_body = &DAT_006dace0;
                    sprintf(f.text, f.repair_body, (&PTR_s_Electrical_System_0071d330)[f.best_index], f.durability,
                        f.best);
                    LoadStringA(DAT_006f7348, 0x68, &DAT_006e8a00, 0xff);
                    f.repair_caption = &DAT_006e8a00;
                    FUN_0044d760(DAT_006e932c, f.text, f.repair_caption, 0);
                    f.durability = f.best;
                }
            }
        }
    }
    sprintf(&DAT_00690a10 + 0x1c2, &DAT_0071b628, f.durability);
    FUN_0044eb90(9, 0);
    FUN_00509e50(0x7f02);
    for (f.i = 0; DAT_0071760c > f.i; f.i = f.i + 1) {
        *(unsigned int *)(&DAT_00692fac + f.i * 0x40) = *(unsigned int *)(&DAT_00692fac + f.i * 0x40) | 3;
    }
    FUN_0045c0a0(1);
    if ((teams[f.car].field_afa < 300) &&
        (chassis[DAT_006dc7e0][DAT_0058a5fc].season_built ==
        teams[DAT_006dc7e0].field_af8)) {
        teams[f.car].field_afa =
            (short)(teams[f.car].field_afa + f.durability);
    }
    if (teams[f.car].field_afc < 100) {
        teams[f.car].field_afc =
            (short)(teams[f.car].field_afc + f.durability);
    }
    teams[f.car].field_0dd = (unsigned char)f.durability;
    FUN_00475390(f.car, 0x15, f.durability * 2000);
    for (f.i = 0; f.i < 0x27; f.i = f.i + 1) {
        cars[f.i].status = 8;
    }
    FUN_004f7d80(DAT_0071b33c, DAT_00713d40);
    DAT_0066d40a = 0;
    cars[DAT_0058a5f8].tyre_set = 0;
    cars[DAT_0058a5f8].lap = 0;
    cars[DAT_0058a5f8].laps_since_pit = 0xffff;
    cars[DAT_0058a5f8].pit_wish = 0;
    cars[DAT_0058a5f8].status = 0;
    cars[DAT_0058a5f8].braking = 1;
    cars[DAT_0058a5f8].fuel_laps = 5;
    cars[DAT_0058a5f8].pit_lap[0] = 3;
    cars[DAT_0058a5f8].tyres[0].condition = 0x5a;
    cars[DAT_0058a5f8].tyres[0].laps = 3;
    FUN_005235a0();
    DAT_0067d82c = 0;
    DAT_00651596 = 0;
    FUN_00489aa0(DAT_0058a5fc, (int)DAT_006dc7e0);
    FUN_00489dd0(DAT_0058a5fc, (int)DAT_006dc7e0);
    FUN_0050c940(DAT_0058a5f8, 0x14);
    FUN_004875c0();
}
