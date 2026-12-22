// MATCH: exact
// Oracle function at virtual address 0x004ab2b0.

#include "result.h"

extern int network_player;
extern int network_mode;
extern char weather_now;
extern char DAT_0064604c;
extern char DAT_006b1ca0[];
extern char DAT_006b1ca2[];
extern char DAT_006b1ca4[];
extern char DAT_006b1ca8[];
extern char DAT_006b1caa[];
extern char DAT_006b1cac[];
extern char qualifying_count[];
extern int send_packet();

void FUN_004ab2b0(void)
{
#pragma pack(push, 1)
    struct {
        int local_16c;
        char pad_1[8];
        short local_160;
        short local_15e;
        short local_15c;
        char pad_2[14];
        char local_14c;
        char local_14b;
        char local_14a;
        char local_149;
        char local_148;
        char local_147;
        short local_146;
        char local_144[1];
        char local_143[1];
        char local_142[1];
        char local_141[1];
        char local_140[1];
        char local_13f[1];
        char local_13e[314];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = 0;
    if (network_mode != 0 && network_player == 0) {
        for (_f.local_16c = 0; *(short *)qualifying_count > _f.local_16c; _f.local_16c++) {
            *(char *)(_f.local_144 + _f.local_16c * 8) = *(char *)(DAT_006b1ca2 + _f.local_16c * 0x1a);
            *(char *)(_f.local_143 + _f.local_16c * 8) = *(char *)(DAT_006b1ca4 + _f.local_16c * 0x1a);
            *(char *)(_f.local_140 + _f.local_16c * 8) = *(char *)(DAT_006b1ca8 + _f.local_16c * 0x1a);
            *(char *)(_f.local_13f + _f.local_16c * 8) = *(char *)(DAT_006b1caa + _f.local_16c * 0x1a);
            *(short *)(_f.local_13e + _f.local_16c * 8) = qualifying_times[_f.local_16c].fraction;
            *(char *)(_f.local_142 + _f.local_16c * 8) = *(char *)(DAT_006b1ca0 + _f.local_16c * 0x1a);
            *(char *)(_f.local_141 + _f.local_16c * 8) = qualifying_times[_f.local_16c].unknown_10[2];
        }
        _f.local_4 = *(short *)DAT_006b1cac + (*(short *)DAT_006b1ca8 * 0x3c + *(short *)DAT_006b1caa) * 0x3e8;
        _f.local_4 = _f.local_4 * 0x6b;
        _f.local_4 = _f.local_4 / 0x64;
        _f.local_160 = _f.local_4 / 0xea60;
        _f.local_15e = _f.local_4 / 0x3e8 - _f.local_160 * 0x3c;
        _f.local_15c = _f.local_4 % 0x3e8;
        _f.local_14c = *(char *)qualifying_count;
        _f.local_14b = weather_now;
        _f.local_149 = DAT_0064604c;
        _f.local_14a = 1;
        _f.local_148 = (char)_f.local_160;
        _f.local_147 = (char)_f.local_15e;
        _f.local_146 = _f.local_15c;
        send_packet(0x1a, 0, 0xfe, 0, (int)&_f.local_14c, (*(short *)qualifying_count + 1) * 8);
    }
}
