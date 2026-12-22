// MATCH: exact
// Oracle function at virtual address 0x004d5790.

#include "track.h"

extern unsigned char DAT_005c9494;
extern int save_file();
extern int FUN_004d59a0();
extern int FUN_004d5ca0();
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
extern int sprintf();

int __stdcall FUN_004d5790(int handle, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int track;
        char name[20];
        int local_4;
    } _f;
#pragma pack(pop)

    switch (param_2 & 0xffff) {
    case 0x110:
        _f.local_4 = GetDlgItem(handle, 0x3ee);
        for (_f.track = 0; _f.track < 0x14; _f.track++) {
        }
        SendMessageA(_f.local_4, 0x186, 0, 0);
        _f.local_4 = GetDlgItem(handle, 0x3fe);
        for (_f.track = 0; _f.track < 0x18; _f.track++) {
        }
        FUN_004d5ca0(handle, 0);
        return 1;
    case 0x111:
        switch (param_3 & 0xffff) {
        case 1:
            FUN_004d59a0(handle, DAT_005c9494);
            for (_f.track = 0; _f.track < 0x14; _f.track++) {
                sprintf((int)_f.name, "gpdata%d.ste", _f.track);
                save_file((int)_f.name, (int)(tracks[_f.track].name), 0x94);
            }
        case 2:
            EndDialog(handle, 0);
            return 1;
        case 0x3ee:
            if (((unsigned int)param_4 >> 0x10 & 0xffff) == 1) {
                _f.local_4 = GetDlgItem(handle, 0x3ee);
                FUN_004d59a0(handle, DAT_005c9494);
                DAT_005c9494 = SendMessageA(_f.local_4, 0x188, 0, 0);
                FUN_004d5ca0(handle, DAT_005c9494);
            }
            return 1;
        }
        break;
    }
    return 0;
}
