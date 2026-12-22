// MATCH: exact
// Oracle function at virtual address 0x00459eb0.

#include "engine.h"
#include "part.h"
#include "chassis.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_0;
extern int unused_1;
extern int unused_2;

int chassis_parts_score(int team, int seat)
{
#pragma pack(push, 1)
    struct {
        char local_c[1];
        char local_b[3];
        int part;
        int score;
    } _f;
#pragma pack(pop)

    _f.part = (int)(chassis[team][seat].part);
    _f.score = parts[*(unsigned char *)(_f.part)].score;
    _f.score += parts[*(unsigned char *)(_f.part + 1) + 16].score;
    _f.score += parts[*(unsigned char *)(_f.part + 2) + 32].score;
    _f.score += parts[*(unsigned char *)(_f.part + 3) + 48].score;
    _f.score += parts[*(unsigned char *)(_f.part + 4) + 64].score;
    _f.score += parts[*(unsigned char *)(_f.part + 5) + 80].score;
    _f.score += parts[*(unsigned char *)(_f.part + 6) + 96].score;
    _f.score += parts[*(unsigned char *)(_f.part + 0xa) + 160].score;
    _f.score += parts[*(unsigned char *)(_f.part + 7) + 128].score;
    _f.score += parts[*(unsigned char *)(_f.part + 8) + 112].score;
    _f.score += parts[*(unsigned char *)(_f.part + 9) + 144].score;
    _f.score += parts[*(unsigned char *)(_f.part + 0xc) + 192].score;
    _f.score += parts[*(unsigned char *)(_f.part + 0xb) + 176].score;
    _f.score += parts[*(unsigned char *)(_f.part + 0xd) + 208].score;
    _f.score += parts[*(unsigned char *)(_f.part + 0xe) + 224].score;
    _f.score += parts[*(unsigned char *)(_f.part + 0xf) + 240].score;
    _f.score += parts[*(unsigned char *)(_f.part + 0x10) + 256].score;
    _f.score += parts[*(unsigned char *)(_f.part + 0x11) + 272].score;
    _f.score += parts[*(unsigned char *)(_f.part + 0x12) + 288].score;
    _f.score += *(short *)(_f.part + 0x76);
    _f.score += engines[teams[team].engine].weight;
    *(int *)_f.local_c = *(unsigned short *)(_f.part + 0x14);
    if ((*(int *)_f.local_c & 1) != 0) {
        _f.score += 8;
    }
    if ((*(int *)_f.local_c & 2) != 0) {
        _f.score += 3;
    }
    if ((*(int *)_f.local_c & 4) != 0) {
        _f.score += 5;
    }
    if ((*(int *)_f.local_c & 8) != 0) {
        _f.score += 2;
    }
    if ((*(int *)_f.local_c & 0x10) != 0) {
        _f.score += 2;
    }
    if ((*(int *)_f.local_c & 0x20) != 0) {
        _f.score += 5;
    }
    if ((*(int *)_f.local_c & 0x40) != 0) {
        _f.score += 7;
    }
    if ((*(int *)_f.local_c & 0x80) != 0) {
        _f.score += 3;
    }
    if ((*(int *)_f.local_b & 1) != 0) {
        _f.score += 8;
    }
    _f.score += 0xe8;
    return _f.score;
}
