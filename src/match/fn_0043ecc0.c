// MATCH: exact
// Oracle function at virtual address 0x0043ecc0.

#include "driver.h"
#include "team.h"

extern char DAT_0069c860[];
extern int DAT_0069c998;
extern char DAT_0069f61e[];
extern char DAT_006adb20[];
extern char DAT_006adb21[];
extern char DAT_006adb22[];
extern char driver_names[];
extern char text_buffer[];
extern char DAT_006dd500[];
extern int main_window;
extern int app_instance;
extern int DAT_00713cf0;
extern int panel_control;
extern char DAT_007170f8[];
extern char DAT_007170fc[];
extern int FUN_00406830();
extern int FUN_00406e20();
extern int driver_name();
extern int FUN_0043ebd0();
extern int FUN_0043f200();
extern int FUN_0043f840();
extern int FUN_0043fca0();
extern int FUN_00440070();
extern int FUN_00449390();
extern int FUN_0044d760();
extern int FUN_0046f700();
extern int FUN_00472f60();
extern int trim_name();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atoi();
extern int memcpy();
extern int sprintf();
extern int strcpy();

void FUN_0043ecc0(void)
{
#pragma pack(push, 1)
    struct {
        int local_1a8;
        int local_1a4;
        char local_1a0[200];
        char local_d8[200];
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (panel_control) {
    case -1:
        FUN_0046f700(0x1b, 0x1d);
        return;
    case 0:
    case 0x1a:
        FUN_00406e20(4);
        if (panel_control == 0x1a) {
            FUN_0043fca0();
        }
        else {
            FUN_00449390();
        }
        return;
    case 0x1e:
        FUN_00472f60(panel_control, 0);
        if (drivers[DAT_0069c998].field_30 != 0) {
            drivers[DAT_0069c998].field_30 = 0;
        }
        else {
            drivers[DAT_0069c998].field_30 = 1;
        }
        FUN_00406830(panel_control, 1);
        return;
    case 1:
        memcpy((int)(&drivers[DAT_0069c998]), DAT_00713cf0, 0xae);
        strcpy(driver_name(DAT_0069c998), (int)DAT_0069c860);
        FUN_00406e20(4);
        FUN_00449390();
        return;
    case 0x1c:
        _f.local_10 = atoi((int)(DAT_006dd500 + 0x578));
        _f.local_c = FUN_00440070(_f.local_10);
        if (_f.local_c == -1 || _f.local_c == DAT_0069c998) {
            *(char *)(DAT_0069f61e + *(unsigned char *)(DAT_006adb22 + (DAT_0069c998 + 0) * 0xae) + *(unsigned char *)(DAT_006adb21 + DAT_0069c998 * 0xae) * 0xe78) = (char)_f.local_10;
        }
        else {
            trim_name(driver_name(_f.local_c), (int)_f.local_1a0);
            LoadStringA(app_instance, 0x235d, (int)text_buffer, 0xff);
            _f.local_1a4 = (int)text_buffer;
            sprintf((int)_f.local_d8, _f.local_1a4, (int)_f.local_1a0);
            LoadStringA(app_instance, 0x116d, (int)text_buffer, 0xff);
            _f.local_1a8 = (int)text_buffer;
            FUN_0044d760(main_window, (int)_f.local_d8, _f.local_1a8, 0);
            sprintf((int)(DAT_006dd500 + 0x578), (int)DAT_007170f8, *(unsigned char *)(DAT_0069f61e + *(unsigned char *)(DAT_006adb22 + (DAT_0069c998 + 0) * 0xae) + *(unsigned char *)(DAT_006adb21 + DAT_0069c998 * 0xae) * 0xe78));
            FUN_00406830(0x1c, 0);
        }
        return;
    case 0x1b:
        strcpy((int)(driver_names + (char)drivers[DAT_0069c998].id * 0x15), (int)(DAT_006dd500 + 0x546));
        return;
    case 0x1d:
        drivers[DAT_0069c998].age = atoi((int)(DAT_006dd500 + 0x5aa));
        drivers[DAT_0069c998].age = (drivers[DAT_0069c998].age < 0x2d ? drivers[DAT_0069c998].age : 0x2d) > 0x12 ? (drivers[DAT_0069c998].age < 0x2d ? drivers[DAT_0069c998].age : 0x2d) : 0x12;
        sprintf((int)(DAT_006dd500 + 0x5aa), (int)DAT_007170fc, drivers[DAT_0069c998].age);
        FUN_00406830(0x1d, 0);
        return;
    case 0x1f:
        FUN_00406e20(4);
        FUN_0043f200();
        return;
    case 0x20:
        FUN_00406e20(4);
        FUN_0043f840();
        return;
    default:
        _f.local_8 = (panel_control - 2) / 2;
        _f.local_4 = (int)(DAT_006adb20 + (DAT_0069c998 + 0) * 0xae + _f.local_8 + 0xb);
        if ((panel_control & 1) != 0) {
            if (*(char *)(_f.local_4) < 4) {
                (*(char *)(_f.local_4))++;
            }
        }
        else {
            if (*(char *)(_f.local_4) > 0) {
                (*(char *)(_f.local_4))--;
            }
        }
        FUN_0043ebd0(_f.local_8, 1);
        return;
    }
}
