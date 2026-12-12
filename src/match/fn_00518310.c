// MATCH: exact
// Oracle function at virtual address 0x00518310. Workflow: docs/MATCHING.md

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern short DAT_00638818[];
extern unsigned char DAT_0066dc37;
extern short DAT_00645d00;
extern short DAT_0066d40a;
extern short DAT_0067d9d6;

int FUN_00518310(int car)
{
    if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
        if (*(short *)&((unsigned char *)DAT_00638ba8)[car * 0x606 + 0x24] != DAT_0057b2e6) {
            return 0;
        }
    } else {
        if (*(short *)&((unsigned char *)DAT_00638ba8)[car * 0x606 + 0x1a] < 1) {
            return 0;
        }
        if ((DAT_0066dc37 == 4 || DAT_0066dc37 == 5) && *(short *)&((unsigned char *)DAT_00638ba8)[car * 0x606 + 0x1a] <= 1) {
            return 0;
        }
    }
    if (DAT_00638818[car * 7] < 1) {
        return 0;
    }
    if (DAT_00645d00 != car || (*(short *)&((unsigned char *)DAT_00638ba8)[car * 0x606 + 0x74] & 0x200) != 0) {
        return 0;
    }
    if (DAT_0066d40a == 0 || *(short *)&((unsigned char *)DAT_00638ba8)[car * 0x606 + 6] == 0x8d) {
        return 0;
    }
    if (DAT_0067d9d6 != 0) {
        return 0;
    }
    return 1;
}
