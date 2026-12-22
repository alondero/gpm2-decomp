// MATCH: exact
// Oracle function at virtual address 0x004b3770.

#define WIN32_LEAN_AND_MEAN
#define mciGetErrorStringA mciGetErrorStringA_hidden
#define mciSendCommandA mciSendCommandA_hidden
#include <windows.h>
typedef DWORD MCIERROR;
typedef unsigned long DWORD_PTR;
#undef mciGetErrorStringA
#undef mciSendCommandA

extern unsigned int DAT_0061b230;
extern unsigned int DAT_0061b23c;
extern unsigned short DAT_007191f4;
extern char s_waveaudio_00719478[];
int FUN_004b38b0(void);
int __stdcall mciGetErrorStringA(int, int, int);
int __stdcall mciSendCommandA(int, int, int, int);

MCIERROR FUN_004b3770(int param_1, unsigned int param_2, unsigned int param_3)
{
    struct frame {
        unsigned char local_f0 [4];
        int local_ec;
        char *local_e8;
        unsigned int local_e4;
        unsigned int gap_dc;
        unsigned int local_dc;
        unsigned int local_d8;
        unsigned int gap_d0;
        CHAR local_d0 [199];
        unsigned char pad_5;
        MCIERROR local_8;
    } f;

    Sleep(3);
    FUN_004b38b0();
    if (DAT_007191f4 == 0) {
        f.local_e8 = s_waveaudio_00719478;
        f.local_e4 = param_3;
        f.local_8 = mciSendCommandA(0, 0x803, 0x2200, (DWORD_PTR)f.local_f0);
        if (f.local_8 != 0) {
            mciGetErrorStringA(f.local_8, f.local_d0, 200);
            return f.local_8;
        }
        else {
            DAT_007191f4 = f.local_ec;
        }
    }
    f.local_dc = param_2;
    if ((param_1 & 1) != 0) {
        f.local_d8 = DAT_0061b230;
    }
    else {
        f.local_d8 = 0;
    }
    Sleep(3);
    f.local_8 = mciSendCommandA((unsigned int)DAT_007191f4, 0x806, 1, (DWORD_PTR)&f.local_dc);
    if (f.local_8 != 0) {
        DAT_0061b23c = 0;
        mciGetErrorStringA(f.local_8, f.local_d0, 200);
        return f.local_8;
    }
    else {
        DAT_0061b23c = 1;
    }
    Sleep(3);
    return 0;
}
