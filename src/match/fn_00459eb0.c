// MATCH: exact
// Oracle function at virtual address 0x00459eb0.

#include "engine.h"
#include "part.h"
#include "chassis.h"
#include "team.h"

int chassis_parts_score(int team, int seat)
{
    int the_part;
    int score_8;
    struct {
        char local_c[1];
        char local_b[3];
    } the_record;

    the_part = (int)(chassis[team][seat].part);
    score_8 = parts[*(unsigned char *)(the_part)].score;
    score_8 += parts[*(unsigned char *)(the_part + 1) + 16].score;
    score_8 += parts[*(unsigned char *)(the_part + 2) + 32].score;
    score_8 += parts[*(unsigned char *)(the_part + 3) + 48].score;
    score_8 += parts[*(unsigned char *)(the_part + 4) + 64].score;
    score_8 += parts[*(unsigned char *)(the_part + 5) + 80].score;
    score_8 += parts[*(unsigned char *)(the_part + 6) + 96].score;
    score_8 += parts[*(unsigned char *)(the_part + 0xa) + 160].score;
    score_8 += parts[*(unsigned char *)(the_part + 7) + 128].score;
    score_8 += parts[*(unsigned char *)(the_part + 8) + 112].score;
    score_8 += parts[*(unsigned char *)(the_part + 9) + 144].score;
    score_8 += parts[*(unsigned char *)(the_part + 0xc) + 192].score;
    score_8 += parts[*(unsigned char *)(the_part + 0xb) + 176].score;
    score_8 += parts[*(unsigned char *)(the_part + 0xd) + 208].score;
    score_8 += parts[*(unsigned char *)(the_part + 0xe) + 224].score;
    score_8 += parts[*(unsigned char *)(the_part + 0xf) + 240].score;
    score_8 += parts[*(unsigned char *)(the_part + 0x10) + 256].score;
    score_8 += parts[*(unsigned char *)(the_part + 0x11) + 272].score;
    score_8 += parts[*(unsigned char *)(the_part + 0x12) + 288].score;
    score_8 += *(short *)(the_part + 0x76);
    score_8 += engines[teams[team].engine].weight;
    *(int *)the_record.local_c = *(unsigned short *)(the_part + 0x14);
    if ((*(int *)the_record.local_c & 1) != 0) {
        score_8 += 8;
    }
    if ((*(int *)the_record.local_c & 2) != 0) {
        score_8 += 3;
    }
    if ((*(int *)the_record.local_c & 4) != 0) {
        score_8 += 5;
    }
    if ((*(int *)the_record.local_c & 8) != 0) {
        score_8 += 2;
    }
    if ((*(int *)the_record.local_c & 0x10) != 0) {
        score_8 += 2;
    }
    if ((*(int *)the_record.local_c & 0x20) != 0) {
        score_8 += 5;
    }
    if ((*(int *)the_record.local_c & 0x40) != 0) {
        score_8 += 7;
    }
    if ((*(int *)the_record.local_c & 0x80) != 0) {
        score_8 += 3;
    }
    if ((*(int *)the_record.local_b & 1) != 0) {
        score_8 += 8;
    }
    score_8 += 0xe8;
    return score_8;
}
