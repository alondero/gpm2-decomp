// MATCH: exact
// Oracle function at virtual address 0x00489800.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "course.h"
#include "track.h"

extern char grid_slots;
extern int split_point_1;
extern int split_point_2;
extern short track_points;
extern char flag_picture;
extern short track_path;
extern unsigned int scratch_buffer;
extern short track_number;
extern unsigned short _DAT_00638800;
extern char s_flagpics_edy_007188a8[];
extern char s_tinycars_edy_007188cc[];
extern char s_tracks_file_d_trd_007188f0[];
extern char s_tracks_track_d_trk_007188b8[];
extern char s_tracks_track_d_ttd_007188dc[];
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
unsigned int load_file_block(LPCSTR name, LPVOID buffer, UINT size, char block);
int sprintf();

void load_race_track(void)
{
    char name [100];

    load_file_block(s_flagpics_edy_007188a8, &flag_picture, 0x800,
        tracks[track_number - 1].country);
    sprintf(name, s_tracks_track_d_trk_007188b8, (int)track_number);
    load_file(name, &track_path, 20000);
    load_file(s_tinycars_edy_007188cc, scratch_buffer, 0x5a68);
    sprintf(name, s_tracks_track_d_ttd_007188dc, (int)track_number);
    load_file(name, &grid_slots, 0x140);
    track_points = track_path * 2;
    _DAT_00638800 = 0x16b;
    sprintf(name, s_tracks_file_d_trd_007188f0, (int)track_number);
    load_file(name, &course, 0xf63e);
    split_point_1 = (int)track_points / 3;
    split_point_2 = (track_points * 2) / 3;
    split_point_1 &= -2;
    split_point_2 &= -2;
}
