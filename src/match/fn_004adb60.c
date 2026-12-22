// MATCH: exact
// Oracle function at virtual address 0x004adb60.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#define strncmp strncmp_hidden
#include <windows.h>
#undef strcpy
#undef strncmp

extern unsigned char DAT_0061b270;
extern unsigned char DAT_0069ced0;
extern unsigned char DAT_0069d240;
extern unsigned char DAT_0069dc50;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069e890;
extern unsigned char DAT_0069def0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006ac4e0;
extern unsigned char DAT_006aceb0;
extern unsigned char DAT_006ad150;
extern unsigned char DAT_006adb20;
extern unsigned char DAT_006b10e0;
extern unsigned char DAT_006b1620;
extern unsigned char DAT_006b30e0;
extern unsigned char DAT_006b37d0;
extern unsigned char DAT_006b3d30;
extern unsigned char DAT_006b60d0;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_00716250;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
extern char s_GPM__v2_00_XX_00719198[];
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_004ada40(HFILE param_1, int param_2, int param_3);
int strcpy();
int strncmp();

unsigned int FUN_004adb60(HFILE param_1)
{
    struct {
        char *message2;
        char *message1;
        int limit;
        short loop[2];
        int total;
        char header[252];
        short tail[2];
    } frame;

    _lread(param_1, frame.header, 0xe);
    frame.total = 0xe;
    if (strncmp(frame.header, s_GPM__v2_00_XX_00719198, 5) != 0) {
        LoadStringA(DAT_006f7348, 0x17b4, &DAT_006e8a00, 0xff);
        frame.message1 = &DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x17b3, &DAT_006dace0, 0xff);
        frame.message2 = &DAT_006dace0;
        FUN_0044d760(DAT_006e932c, frame.message2, frame.message1, 0);
        return 0;
    }
    else {
        strcpy(&DAT_0061b270, frame.header);
        _lread(param_1, frame.loop, 2);
        _lread(param_1, frame.tail, 2);
        frame.total = frame.total + 4;
        _lread(param_1, &DAT_0069ced0, 0x60);
        frame.total = frame.total + 0x60;
        _lread(param_1, &DAT_00716250, 0xc);
        frame.total = frame.total + 0xc;
        _lread(param_1, &DAT_006b37d0, 0x2c);
        frame.total = frame.total + 0x2c;
        _lread(param_1, &DAT_0069e0f0, 0x118);
        frame.total = frame.total + 0x118;
        _lread(param_1, &DAT_006b1620, 0x67b);
        frame.total = frame.total + 0x67b;
        _lread(param_1, &DAT_006b10e0, 0x294);
        frame.total = frame.total + 0x294;
        _lread(param_1, &DAT_006aceb0, 0x294);
        frame.total = frame.total + 0x294;
        _lread(param_1, &DAT_0069dc50, 0x294);
        frame.total = frame.total + 0x294;
        _lread(param_1, &DAT_006b30e0, 0x294);
        frame.total = frame.total + 0x294;
        _lread(param_1, &DAT_0069e890, 0x140);
        frame.total = frame.total + 0x140;
        _lread(param_1, &DAT_006b60d0, 0x140);
        frame.total = frame.total + 0x140;
        FUN_004ada40(param_1, &PTR_s_Flavio_Briatore_0071d168, 0x10);
        for (frame.loop[0] = 0; frame.loop[0] < 0xe; frame.loop[0]++) {
            _lread(param_1, &DAT_0069eb30 + frame.loop[0] * 0xe78, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &DAT_0069eb30 + frame.loop[0] * 0xe78 + 1, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &DAT_0069eb30 + frame.loop[0] * 0xe78 + 5, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &DAT_0069eb30 + frame.loop[0] * 0xe78 + 2, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &DAT_0069eb30 + frame.loop[0] * 0xe78 + 3, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &DAT_0069eb30 + frame.loop[0] * 0xe78 + 4, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &DAT_0069eb30 + frame.loop[0] * 0xe78 + 0x28, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &DAT_0069eb30 + frame.loop[0] * 0xe78 + 0x29, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &DAT_0069eb30 + frame.loop[0] * 0xe78 + 0xb, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &DAT_0069eb30 + frame.loop[0] * 0xe78 + 0xaee, 3);
            frame.total = frame.total + 3;
        }
        for (frame.loop[0] = 0; frame.loop[0] < 0x4e; frame.loop[0]++) {
            _lread(param_1, &DAT_006adb20 + frame.loop[0] * 0xae + 0xb, 0xc);
            frame.total = frame.total + 0xc;
            _lread(param_1, &DAT_006adb20 + frame.loop[0] * 0xae, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &DAT_006adb20 + frame.loop[0] * 0xae + 1, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &DAT_006adb20 + frame.loop[0] * 0xae + 2, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &DAT_006adb20 + frame.loop[0] * 0xae + 0xa, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &DAT_006adb20 + frame.loop[0] * 0xae + 0x30, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &DAT_006adb20 + frame.loop[0] * 0xae + 0x2c, 4);
            frame.total = frame.total + 4;
            _lread(param_1, &DAT_006adb20 + frame.loop[0] * 0xae + 4, 4);
            frame.total = frame.total + 4;
            _lread(param_1, &DAT_006adb20 + frame.loop[0] * 0xae + 0x18, 4);
            frame.total = frame.total + 4;
            _lread(param_1, &DAT_006adb20 + frame.loop[0] * 0xae + 0x1c, 4);
            frame.total = frame.total + 4;
            _lread(param_1, &DAT_006adb20 + frame.loop[0] * 0xae + 0x20, 2);
            frame.total = frame.total + 2;
            _lread(param_1, &DAT_006adb20 + frame.loop[0] * 0xae + 0x22, 2);
            frame.total = frame.total + 2;
            _lread(param_1, &DAT_006adb20 + frame.loop[0] * 0xae + 0x24, 2);
            frame.total = frame.total + 2;
            _lread(param_1, &DAT_006adb20 + frame.loop[0] * 0xae + 0x26, 2);
            frame.total = frame.total + 2;
            _lread(param_1, &DAT_006adb20 + frame.loop[0] * 0xae + 0x28, 2);
            frame.total = frame.total + 2;
            _lread(param_1, &DAT_006adb20 + frame.loop[0] * 0xae + 0x2a, 2);
            frame.total = frame.total + 2;
            _lread(param_1, &DAT_006adb20 + frame.loop[0] * 0xae + 0x64, 1);
            frame.total = frame.total + 1;
        }
        frame.limit = 0x10;
        if (frame.tail[0] == 1) {
            frame.limit = 0x1e;
        }
        for (frame.loop[0] = 0; frame.loop[0] < frame.limit; frame.loop[0]++) {
            _lread(param_1, &DAT_0069def0 + frame.loop[0] * 0x20 + 0x11, 1);
            frame.total = frame.total + 1;
        }
        for (frame.loop[0] = 0; frame.loop[0] < 0x20; frame.loop[0]++) {
            _lread(param_1, &DAT_006b3d30 + frame.loop[0] * 0x4c + 0x10, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &DAT_006b3d30 + frame.loop[0] * 0x4c + 1, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &DAT_006b3d30 + frame.loop[0] * 0x4c, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &DAT_006ac4e0 + frame.loop[0] * 0x4c + 0x10, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &DAT_006ac4e0 + frame.loop[0] * 0x4c + 1, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &DAT_006ac4e0 + frame.loop[0] * 0x4c, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &DAT_006ad150 + frame.loop[0] * 0x4c + 0x10, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &DAT_006ad150 + frame.loop[0] * 0x4c + 1, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &DAT_006ad150 + frame.loop[0] * 0x4c, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &DAT_0069d240 + frame.loop[0] * 0x4e + 0x10, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &DAT_0069d240 + frame.loop[0] * 0x4e + 1, 1);
            frame.total = frame.total + 1;
            _lread(param_1, &DAT_0069d240 + frame.loop[0] * 0x4e, 1);
            frame.total = frame.total + 1;
        }
    }
    return 1;
}
