// MATCH: exact
// Oracle function at virtual address 0x004f17c0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char DAT_005b0224;
extern short DAT_00645d02;
extern char DAT_00692f9c;
extern int DAT_0069c998;
extern unsigned char DAT_0069eb48;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e574c;
extern unsigned char DAT_006e8a00;
extern char DAT_006e8b10;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern int DAT_00717610;
int FUN_00409dc0(char param_1);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0044ead0(int a1);
int FUN_00450ad0(void);
int FUN_004c3df0(void);
int FUN_004ef350();
int FUN_004f1c60(unsigned char param_1);
int FUN_004f2e30(unsigned int param_1);
int sprintf();

void FUN_004f17c0(void)
{
#pragma pack(push, 1)
    struct {
        int cc;
        int ss;
        int local_ac;
        int ff;
        int vv;
        char local_a0;
        unsigned char _pad1[3];
        char local_9c [152];
    } _f;
#pragma pack(pop)

    _f.local_a0 = 0;
    switch (DAT_00717610) {
    case 0:
        if (DAT_00645d02 == 10) {
        }
        else {
            FUN_00409dc0(0);
        }
        break;
    case 1:
        if ((&DAT_0069eb48)[DAT_006dc7e0 * 0xe78] == 5) {
            LoadStringA(DAT_006f7348, 0x2221, &DAT_006e8a00, 0xff);
            _f.vv = (int)&DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x22f7, &DAT_006dace0, 0xff);
            _f.ff = (int)&DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.ff, _f.vv, 0);
            break;
        }
        if (DAT_00645d02 == 10) {
            FUN_004c3df0();
        }
        else {
            FUN_004ef350();
        }
        break;
    default:
        if (DAT_006e8ef0 == '\n') {
            _f.local_ac = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
        }
        else {
            _f.local_ac = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
        }
        if (_f.local_ac < 100) {
            DAT_0069c998 = DAT_00717610 - 2;
            DAT_005b0224 = FUN_004f1c60(DAT_0069c998);
            if (DAT_005b0224 > 4) {
                LoadStringA(DAT_006f7348, 0x22f6, &DAT_006dace0, 0xff);
                _f.ss = (int)&DAT_006dace0;
                sprintf(_f.local_9c, _f.ss, &DAT_006e8b10 + DAT_0069c998 * 0x24);
                LoadStringA(DAT_006f7348, 0x2221, &DAT_006e8a00, 0xff);
                _f.cc = (int)&DAT_006e8a00;
                FUN_0044d760(DAT_006e932c, _f.local_9c, _f.cc, 0);
            }
            else {
                FUN_0044ead0(0);
                FUN_004f2e30(2);
            }
        }
        else {
            FUN_00450ad0();
        }
        break;
    }
}
