// MATCH: exact
// Oracle function at virtual address 0x004fa5e0.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define memcpy memcpy_hidden
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef atoi
#undef memcpy
#undef rand
#undef sprintf
#include "control.h"
#include "car.h"
#include "team.h"

extern int DAT_00589fdc;
extern int DAT_00589fe0;
extern int DAT_0058a5f8;
extern int DAT_0058a5fc;
extern int DAT_0058a600;
extern short DAT_00645d02;
extern char DAT_00690a10;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern unsigned char DAT_006ba644;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char title_buffer;
extern int main_window;
extern int app_instance;
extern int DAT_00713cf0;
extern int active_control;
extern char DAT_0071b5f8;
extern char DAT_0071b5fc;
extern int _DAT_00589fe4;
int FUN_00407790(int a1, int a2);
int FUN_00414540(int param_1);
int FUN_00448b50(int param_1, unsigned char param_2, unsigned int param_3);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0044ead0(int a1);
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_00465780(int param_1);
int FUN_0046a170(void);
int FUN_004f9db0(int param_1);
int FUN_004faa90(void);
int FUN_004fae40(void);
int FUN_004faf00(void);
int FUN_004faff0();
int FUN_004fb070();
int FUN_004fb610();
int FUN_004fbcc0(void);
int atoi();
int memcpy();
int rand();
int sprintf();

void FUN_004fa5e0(void)
{
    int ff;
    int ss;
    struct {
        int iVar3;
        int sVar1;
        unsigned int uVar2;
    } s;

    DAT_00645d02 = 7;
    if ((active_control >= 1) && (active_control <= 4)) {
        DAT_0069c994 = DAT_0058a600;
        DAT_0069c998 = DAT_0058a5fc;
        DAT_0069c99c = DAT_0058a5f8;
    }
    switch(active_control) {
    case 0:
        break;
    case 4:
        DAT_00589fdc = 1;
        FUN_0046a170();
        break;
    case 5:
        DAT_0069c998 = DAT_0058a5fc;
        teams[player_team].field_0dd = (char)atoi(&DAT_00690a10 + 0x1c2);
        FUN_00465780(4);
        break;
    case 6:
        teams[player_team].field_0dd = (char)atoi(&DAT_00690a10 + 0x1c2);
        FUN_004fb610();
        break;
    case 7:
        teams[player_team].field_0dd = (char)atoi(&DAT_00690a10 + 0x1c2);
        if (teams[player_team].test_count < 0xc) {
            FUN_004fbcc0();
        }
        else {
            LoadStringA(app_instance, 0x2733, &title_buffer, 0xff);
            ff = (int)&title_buffer;
            LoadStringA(app_instance, 0x2732, &text_buffer, 0xff);
            ss = (int)&text_buffer;
            FUN_0044d760(main_window, ss, ff, 0);
        }
        break;
    case 8:
        s.iVar3 = FUN_004f9db0(DAT_0058a5fc);
        if ((s.iVar3 + 0) != DAT_0058a5fc) {
            _DAT_00589fe4 = (int)cars[DAT_0058a5f8].driver;
            DAT_0058a5fc = s.iVar3;
            DAT_0058a5f8 = player_team * 3 + s.iVar3;
            if (DAT_006ba644 != 0) {
                DAT_00589fe0 = 0;
                s.sVar1 = cars[DAT_0058a5f8].driver;
                memcpy((void *)((int)DAT_00713cf0 + 0x1000), DAT_00713cf0, 0x1000);
                FUN_00414540((int)s.sVar1);
                s.sVar1 = (rand() * 3) / 0x7fff;
                switch (s.sVar1) {
                case 1:
                    FUN_00407790((void *)FUN_004faf00, 10);
                    break;
                case 2:
                    FUN_00407790((void *)FUN_004fae40, 10);
                    break;
                default:
                    FUN_00407790((void *)FUN_004faa90, 10);
                    break;
                }
            }
            else {
                FUN_0044ead0(0);
            }
        }
        break;
    case 9:
        s.uVar2 = atoi(&DAT_00690a10 + 0x1c2);
        break;
    case 10:
        s.uVar2 = atoi(&DAT_00690a10 + 0x1c2);
        sprintf(&DAT_00690a10 + 0x1c2, &DAT_0071b5f8, s.uVar2 + 1);
        FUN_0044eb90(9, 0);
        break;
    case 0xb:
        s.uVar2 = atoi(&DAT_00690a10 + 0x1c2);
        if (1 < (int)s.uVar2) {
            sprintf(&DAT_00690a10 + 0x1c2, &DAT_0071b5fc, s.uVar2 - 1);
            FUN_0044eb90(9, 0);
        }
        break;
    case 0xc:
        s.sVar1 = page_controls[active_control].right;
        page_controls[active_control].right = 0x104;
        FUN_00448b50(active_control, 0x15, (void *)FUN_004fb070);
        page_controls[active_control].right = s.sVar1;
        break;
    case 0xd:
        s.sVar1 = page_controls[active_control].right;
        page_controls[active_control].right = 0x104;
        FUN_00448b50(active_control, 0x14, (void *)FUN_004faff0);
        page_controls[active_control].right = s.sVar1;
        break;
    }
}
