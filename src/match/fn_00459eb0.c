// MATCH: exact
// Oracle function at virtual address 0x00459eb0.

#include "part.h"
#include "chassis.h"
#include "team.h"

extern char DAT_0069def4[];

int FUN_00459eb0(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        char local_c[1];
        char local_b[3];
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = (int)(chassis[param_1][param_2].part);
    _f.local_4 = parts[*(unsigned char *)(_f.local_8)].score;
    _f.local_4 += parts[*(unsigned char *)(_f.local_8 + 1) + 16].score;
    _f.local_4 += parts[*(unsigned char *)(_f.local_8 + 2) + 32].score;
    _f.local_4 += parts[*(unsigned char *)(_f.local_8 + 3) + 48].score;
    _f.local_4 += parts[*(unsigned char *)(_f.local_8 + 4) + 64].score;
    _f.local_4 += parts[*(unsigned char *)(_f.local_8 + 5) + 80].score;
    _f.local_4 += parts[*(unsigned char *)(_f.local_8 + 6) + 96].score;
    _f.local_4 += parts[*(unsigned char *)(_f.local_8 + 0xa) + 160].score;
    _f.local_4 += parts[*(unsigned char *)(_f.local_8 + 7) + 128].score;
    _f.local_4 += parts[*(unsigned char *)(_f.local_8 + 8) + 112].score;
    _f.local_4 += parts[*(unsigned char *)(_f.local_8 + 9) + 144].score;
    _f.local_4 += parts[*(unsigned char *)(_f.local_8 + 0xc) + 192].score;
    _f.local_4 += parts[*(unsigned char *)(_f.local_8 + 0xb) + 176].score;
    _f.local_4 += parts[*(unsigned char *)(_f.local_8 + 0xd) + 208].score;
    _f.local_4 += parts[*(unsigned char *)(_f.local_8 + 0xe) + 224].score;
    _f.local_4 += parts[*(unsigned char *)(_f.local_8 + 0xf) + 240].score;
    _f.local_4 += parts[*(unsigned char *)(_f.local_8 + 0x10) + 256].score;
    _f.local_4 += parts[*(unsigned char *)(_f.local_8 + 0x11) + 272].score;
    _f.local_4 += parts[*(unsigned char *)(_f.local_8 + 0x12) + 288].score;
    _f.local_4 += *(short *)(_f.local_8 + 0x76);
    _f.local_4 += *(short *)(DAT_0069def4 + (teams[param_1].engine << 5));
    *(int *)_f.local_c = *(unsigned short *)(_f.local_8 + 0x14);
    if ((*(int *)_f.local_c & 1) != 0) {
        _f.local_4 += 8;
    }
    if ((*(int *)_f.local_c & 2) != 0) {
        _f.local_4 += 3;
    }
    if ((*(int *)_f.local_c & 4) != 0) {
        _f.local_4 += 5;
    }
    if ((*(int *)_f.local_c & 8) != 0) {
        _f.local_4 += 2;
    }
    if ((*(int *)_f.local_c & 0x10) != 0) {
        _f.local_4 += 2;
    }
    if ((*(int *)_f.local_c & 0x20) != 0) {
        _f.local_4 += 5;
    }
    if ((*(int *)_f.local_c & 0x40) != 0) {
        _f.local_4 += 7;
    }
    if ((*(int *)_f.local_c & 0x80) != 0) {
        _f.local_4 += 3;
    }
    if ((*(int *)_f.local_b & 1) != 0) {
        _f.local_4 += 8;
    }
    _f.local_4 += 0xe8;
    return _f.local_4;
}
