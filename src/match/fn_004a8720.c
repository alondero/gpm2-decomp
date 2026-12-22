// MATCH: exact
// Oracle function at virtual address 0x004a8720.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "track.h"

extern void *DAT_0053e188;
extern short DAT_0066d250;
extern short DAT_0066d262;
extern unsigned short race_flags;
extern short season_tracks;
extern short race_index;
extern char DAT_006be700;
extern int main_window;
extern int app_instance;
extern int scratch_buffer;
extern unsigned char DAT_0071505c;
extern short track_number;
extern char DAT_00718c2c;
extern char DAT_00718c30;
extern unsigned short _DAT_006514ce;
extern unsigned short _DAT_0066d3cc;
extern char s_tracks_track_d_ttd_00718c18[];
unsigned int load_file(LPCSTR param_1, LPVOID param_2, UINT param_3);
unsigned int __stdcall FUN_004a8840();
int sprintf();

void FUN_004a8720(void)
{
    if ((race_flags & 8) != 0) {
        track_number = DAT_0066d250 + 1;
    }
    else {
        track_number = (&season_tracks)[race_index] + 1;
    }
    sprintf(&DAT_006be700, s_tracks_track_d_ttd_00718c18, (int)track_number);
    if (load_file(&DAT_006be700, scratch_buffer, 0) == 0) {
        track_number = 0x11;
    }
    sprintf(&DAT_006be700, &DAT_00718c2c, (int)track_number);
    _DAT_0066d3cc = 0;
    DAT_0066d262 = 0;
    _DAT_006514ce = 0;
    if (DAT_0071505c != 0) {
        DAT_0053e188 = (void *)FUN_004a8840;
        DialogBoxParamA(app_instance, &DAT_00718c30, main_window, DAT_0053e188, 0);
    }
    session_track = tracks[track_number - 1];
}
