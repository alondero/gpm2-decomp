// MATCH: exact
// Oracle function at virtual address 0x0048a950.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern short DAT_00647458;
extern int *DAT_00661138;
extern int DAT_0066d1b0;
extern char track_path;
extern char DAT_006be700;
extern short track_number;
extern char s_tracks_track_d_trk_00718904[];
extern char s_tracks_track_d_ttd_00718918[];
unsigned int save_file(LPCSTR name, LPCCH buffer, UINT size);
int FUN_00412f40(long param_1, int param_2, int param_3);
int FUN_004130c0(void);
int FUN_0048aa60(unsigned int x, unsigned int y);
int sprintf();
int strcpy();

void FUN_0048a950(void)
{
    struct frame {
        char text [32];
        unsigned int y;
        unsigned int x;
    } f;

    f.x = 0xd3;
    f.y = 0x36;
    sprintf(f.text, s_tracks_track_d_trk_00718904, (int)track_number);
    DAT_0066d1b0 = &track_path;
    DAT_00661138 = DAT_0066d1b0;
    DAT_0066d1b0 = DAT_0066d1b0 + 4;
    DAT_00647458 = 0;
    f.x = FUN_00412f40(f.x, 0x280, 0);
    f.y = FUN_00412f40(f.y, 0x1cc, 0);
    FUN_0048aa60(f.x, f.y);
    *(short *)DAT_00661138 = DAT_00647458 - 2;
    sprintf(f.text, s_tracks_track_d_ttd_00718918, (int)track_number);
    strcpy(&DAT_006be700, f.text);
    FUN_004130c0(0);
    save_file(&DAT_006be700, (LPCCH)DAT_00661138, (((int)DAT_0066d1b0 - (int)DAT_00661138) >> 1) << 1);
}
