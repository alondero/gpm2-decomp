// MATCH: exact
// Oracle function at virtual address 0x004af9c0.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#define memset memset_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef memcpy
#undef memset
#undef strcpy

#pragma pack(push, 1)
struct copy94 {
    char data[0x94];
};
#pragma pack(pop)

extern int DAT_0054df34;
extern int DAT_0057b2ea;
extern int DAT_0057b2ee;
extern char DAT_00589f00;
extern char DAT_005b0af0;
extern char DAT_005b4300;
extern char DAT_005b7980;
extern char DAT_005b7ae0;
extern char DAT_005bb150;
extern char DAT_005beb90;
extern char DAT_005c80e0;
extern char DAT_00647460;
extern char DAT_006514e0;
extern char DAT_00661110;
extern char DAT_00662c80;
extern char DAT_0066d110;
extern char DAT_0066d3c0;
extern char DAT_0066dc37;
extern char DAT_0066dc40;
extern char DAT_0066e540;
extern char DAT_0067d9d0;
extern short DAT_0067d9d6;
extern char DAT_0069cbb0;
extern char DAT_0069ced0;
extern short DAT_0069cf0e;
extern char DAT_0069e0f0;
extern short DAT_0069eb24;
extern char DAT_0069eb30;
extern char DAT_006ac440;
extern char DAT_006adb1e;
extern char DAT_006b2cd0;
extern char DAT_006b2e30;
extern char DAT_006b4780;
extern char DAT_006b65f0;
extern char DAT_006be750;
extern char DAT_006bec10;
extern char DAT_006dc7e0;
extern char DAT_006dfa30;
extern char DAT_006e8b10;
extern char DAT_00716118;
extern char DAT_0071ac6c;
int FUN_00430c60(void);
int memset();
int strcpy();

unsigned int FUN_004af9c0(HFILE param_1)
{
    unsigned char local_10 [4];
    int local_c;
    short local_8 [2];

    _lread(param_1, local_10, 2);
    _lread(param_1, local_8, 2);
    _lread(param_1, &DAT_00716118, 0x132);
    _lread(param_1, &DAT_0069ced0, 0x60);
    _lread(param_1, &DAT_006dc7e0, 2);
    _lread(param_1, &DAT_005b0af0, 0x14);
    _lread(param_1, &DAT_006b2e30, 0x2a4);
    _lread(param_1, &DAT_006b4780, 0x17a0);
    _lread(param_1, &DAT_006bec10, 0xb4);
    _lread(param_1, &DAT_006be750, 0xb4);
    _lread(param_1, &DAT_006dfa30, 0xd8);
    _lread(param_1, &DAT_006b2cd0, 0x154);
    _lread(param_1, &DAT_006ac440, 0x94);
    _lread(param_1, &DAT_006b65f0, 0xb90);
    _lread(param_1, &DAT_0066d110, 0x94);
    _lread(param_1, &DAT_0069eb24, 2);
    _lread(param_1, &DAT_006adb1e, 1);
    _lread(param_1, &DAT_005c80e0, 0x1a);
    _lread(param_1, &DAT_005beb90, 0x954c);
    _lread(param_1, &DAT_0071ac6c, 1);
    _lread(param_1, &DAT_005b7980, 0x69);
    _lread(param_1, &DAT_006e8b10, 0xb4);
    _lread(param_1, &DAT_0066dc40, 0x222);
    _lread(param_1, &DAT_0066d3c0, 6);
    _lread(param_1, &DAT_006514e0, 0xb6);
    _lread(param_1, &DAT_005b4300, 0x3662);
    _lread(param_1, &DAT_005b7ae0, 0x3662);
    _lread(param_1, &DAT_005bb150, 0x3662);
    _lread(param_1, &DAT_0066e540, 0xa488);
    _lread(param_1, &DAT_00662c80, 0xa488);
    _lread(param_1, &DAT_0067d9d0, 0x126);
    _lread(param_1, &DAT_00647460, 0x27);
    _lread(param_1, &DAT_0069cbb0, 0x30e);
    if (local_8[0] >= 3) {
        _lread(param_1, &DAT_00661110, 0x27);
    }
    else {
        memset(&DAT_00661110, 0, 0x27);
    }
    _lread(param_1, &DAT_0066dc37, 1);
    *(struct copy94 *)&DAT_006ac440 = *(struct copy94 *)(&DAT_006b65f0 + (short)(&DAT_0069cf0e)[DAT_0069eb24] * 0x94);
    DAT_0054df34 = (int)DAT_0067d9d6;
    FUN_00430c60();
    if (DAT_0057b2ee != 0) {
        for (local_c = 0; local_c < (&DAT_0057b2ea)[0]; local_c = 1 + local_c) {
            strcpy((&DAT_00589f00 + local_c * 0x22) + 4,
                &DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[local_c * 0xe78] * 0x14);
        }
    }
    return 1;
}
