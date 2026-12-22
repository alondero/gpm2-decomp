// MATCH: exact
// Oracle function at virtual address 0x004a8720.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "track.h"

extern void *DAT_0053e188;
extern short test_track;
extern short DAT_0066d262;
extern unsigned short race_flags;
extern short season_tracks;
extern short race_index;
extern char file_name_buffer;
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
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
unsigned int __stdcall test_track_dialog();
int sprintf();

void choose_track(void)
{
    if ((race_flags & 8) != 0) {
        track_number = test_track + 1;
    }
    else {
        track_number = (&season_tracks)[race_index] + 1;
    }
    sprintf(&file_name_buffer, s_tracks_track_d_ttd_00718c18, (int)track_number);
    if (load_file(&file_name_buffer, scratch_buffer, 0) == 0) {
        track_number = 0x11;
    }
    sprintf(&file_name_buffer, &DAT_00718c2c, (int)track_number);
    _DAT_0066d3cc = 0;
    DAT_0066d262 = 0;
    _DAT_006514ce = 0;
    if (DAT_0071505c != 0) {
        DAT_0053e188 = (void *)test_track_dialog;
        DialogBoxParamA(app_instance, &DAT_00718c30, main_window, DAT_0053e188, 0);
    }
    session_track = tracks[track_number - 1];
}
