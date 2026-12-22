// MATCH: exact
// Oracle function at virtual address 0x004a8720.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

#pragma pack(push, 1)
typedef struct { unsigned char b[148]; } _copy_148;
#pragma pack(pop)
extern void *DAT_0053e188;
extern char DAT_0066d110;
extern short DAT_0066d250;
extern short DAT_0066d262;
extern unsigned short DAT_0066e508;
extern short DAT_0069cf0e;
extern short DAT_0069eb24;
extern char DAT_006b65f0;
extern char DAT_006be700;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00713cf0;
extern unsigned char DAT_0071505c;
extern short DAT_00718778;
extern char DAT_00718c2c;
extern char DAT_00718c30;
extern unsigned short _DAT_006514ce;
extern unsigned short _DAT_0066d3cc;
extern char s_tracks_track_d_ttd_00718c18[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
unsigned int __stdcall FUN_004a8840();
int sprintf();

void FUN_004a8720(void)
{
    if ((DAT_0066e508 & 8) != 0) {
        DAT_00718778 = DAT_0066d250 + 1;
    }
    else {
        DAT_00718778 = (&DAT_0069cf0e)[DAT_0069eb24] + 1;
    }
    sprintf(&DAT_006be700, s_tracks_track_d_ttd_00718c18, (int)DAT_00718778);
    if (FUN_00403340(&DAT_006be700, DAT_00713cf0, 0) == 0) {
        DAT_00718778 = 0x11;
    }
    sprintf(&DAT_006be700, &DAT_00718c2c, (int)DAT_00718778);
    _DAT_0066d3cc = 0;
    DAT_0066d262 = 0;
    _DAT_006514ce = 0;
    if (DAT_0071505c != 0) {
        DAT_0053e188 = (void *)FUN_004a8840;
        DialogBoxParamA(DAT_006f7348, &DAT_00718c30, DAT_006e932c, DAT_0053e188, 0);
    }
    *(_copy_148 *)(&DAT_0066d110) = *(_copy_148 *)((unsigned int *)(&DAT_006b65f0 + (DAT_00718778 - 1) * 0x94));
}
