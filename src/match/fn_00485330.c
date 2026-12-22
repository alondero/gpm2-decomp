// MATCH: exact
// Oracle function at virtual address 0x00485330.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00589fa4;
extern unsigned char DAT_0066d3b2;
extern unsigned char DAT_00692f9c;
extern int DAT_006973c0;
extern unsigned char DAT_006dc7e0;
extern unsigned char DAT_006e574c;
extern char DAT_006e8ef0;
extern unsigned char DAT_00715080;
extern int DAT_00715090;
extern unsigned int DAT_00715094;
extern int DAT_00717610;
extern unsigned int _DAT_00645fcc;
int FUN_00412760();
int FUN_0044d6a0(int a1, int a2, int a3, int a4);
int FUN_004805b0(void);
int FUN_00485790(void);
int FUN_004875a0(void);
int FUN_004f5770(int param_1);
int FUN_004f58c0(int param_1);
int FUN_004f81f0(int param_1);
unsigned int FUN_00506c40(int param_1, int param_2, int param_3, unsigned int param_4);
int FUN_00533b50();

void FUN_00485330(void)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (DAT_00717610) {
    case 1:
        if ((DAT_0057b2ee != 0) && ((DAT_0057b2e6 + 0) == DAT_00589fa4)) {
            FUN_00506c40(100, 0, 0xfe, 0, &DAT_006dc7e0, 1);
        }
        DAT_0066d3b2 = 0;
        FUN_00533b50();
        DAT_00715080 = 0xff;
        FUN_004805b0();
        FUN_004f81f0(0);
        FUN_004875a0();
        break;
    default:
        if (DAT_006e8ef0 == '\n') {
            _f.local_4 = *(unsigned int *)(&DAT_006e574c + DAT_00715090 * 0x40);
        }
        else {
            _f.local_4 = *(unsigned int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
        }
        if (DAT_006e8ef0 == '\n') {
            _f.local_8 = DAT_00715094 == 1;
        }
        else {
            _f.local_8 = DAT_006973c0 == 1;
        }
        if (_f.local_8) {
            _DAT_00645fcc = _f.local_4;
            FUN_00485790();
        }
        else {
            if (DAT_006e8ef0 == '\n') {
                _f.local_c = DAT_00715094 == 3;
            }
            else {
                _f.local_c = DAT_006973c0 == 3;
            }
            if (_f.local_c) {
                FUN_00412760();
            }
        }
        FUN_0044d6a0(0, 0, 0x280, 0x1cc);
        FUN_004f5770(FUN_004f58c0(1));
        break;
    }
}
