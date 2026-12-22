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
extern char DAT_00678a00;
extern char DAT_006be700;
extern short DAT_00718778;
extern char s_tracks_track_d_trk_00718904[];
extern char s_tracks_track_d_ttd_00718918[];
unsigned int FUN_00403510(LPCSTR param_1, LPCCH param_2, UINT param_3);
int FUN_00412f40(long param_1, int param_2, int param_3);
int FUN_004130c0(void);
int FUN_0048aa60(unsigned int param_1, unsigned int param_2);
int sprintf();
int strcpy();

void FUN_0048a950(void)
{
    struct frame {
        char local_2c [32];
        unsigned int local_c;
        unsigned int local_8;
    } f;

    f.local_8 = 0xd3;
    f.local_c = 0x36;
    sprintf(f.local_2c, s_tracks_track_d_trk_00718904, (int)DAT_00718778);
    DAT_0066d1b0 = &DAT_00678a00;
    DAT_00661138 = DAT_0066d1b0;
    DAT_0066d1b0 = DAT_0066d1b0 + 4;
    DAT_00647458 = 0;
    f.local_8 = FUN_00412f40(f.local_8, 0x280, 0);
    f.local_c = FUN_00412f40(f.local_c, 0x1cc, 0);
    FUN_0048aa60(f.local_8, f.local_c);
    *(short *)DAT_00661138 = DAT_00647458 - 2;
    sprintf(f.local_2c, s_tracks_track_d_ttd_00718918, (int)DAT_00718778);
    strcpy(&DAT_006be700, f.local_2c);
    FUN_004130c0(0);
    FUN_00403510(&DAT_006be700, (LPCCH)DAT_00661138, (((int)DAT_0066d1b0 - (int)DAT_00661138) >> 1) << 1);
}
