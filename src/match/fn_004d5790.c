// MATCH: exact
// Oracle function at virtual address 0x004d5790.

#include "track.h"

extern unsigned char DAT_005c9494;
extern int save_file();
extern int read_track_fields();
extern int fill_track_fields();
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
extern int sprintf();

int __stdcall edit_tracks_dialog(int handle, int param_2, int param_3, int param_4)
{
    char name_2[20];
    int local_1;
    int this_track;

    switch (param_2 & 0xffff) {
    case 0x110:
        local_1 = GetDlgItem(handle, 0x3ee);
        for (this_track = 0; this_track < 0x14; this_track++) {
        }
        SendMessageA(local_1, 0x186, 0, 0);
        local_1 = GetDlgItem(handle, 0x3fe);
        for (this_track = 0; this_track < 0x18; this_track++) {
        }
        fill_track_fields(handle, 0);
        return 1;
    case 0x111:
        switch (param_3 & 0xffff) {
        case 1:
            read_track_fields(handle, DAT_005c9494);
            for (this_track = 0; this_track < 0x14; this_track++) {
                sprintf((int)name_2, "gpdata%d.ste", this_track);
                save_file((int)name_2, (int)(tracks[this_track].name), 0x94);
            }
        case 2:
            EndDialog(handle, 0);
            return 1;
        case 0x3ee:
            if (((unsigned int)param_4 >> 0x10 & 0xffff) == 1) {
                local_1 = GetDlgItem(handle, 0x3ee);
                read_track_fields(handle, DAT_005c9494);
                DAT_005c9494 = SendMessageA(local_1, 0x188, 0, 0);
                fill_track_fields(handle, DAT_005c9494);
            }
            return 1;
        }
        break;
    }
    return 0;
}
