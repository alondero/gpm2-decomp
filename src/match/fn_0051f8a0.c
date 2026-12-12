// MATCH: exact
// Oracle function at virtual address 0x0051f8a0. Workflow: docs/MATCHING.md

extern unsigned char DAT_0066dc37;
extern int DAT_00638ba8;
extern unsigned char DAT_006b479a[];
extern unsigned char DAT_006b47ac[];

#define CARW(off) *(short *)&((unsigned char *)DAT_00638ba8)[car * 0x606 + (off)]
#define CARB(off) ((unsigned char *)DAT_00638ba8)[car * 0x606 + (off)]
#define MIXED(base) *(short *)&base[CARB(0x26) * 0x90 + CARW(0x24) * 0x1b0]

char FUN_0051f8a0(int car)
{
    int value;

    if (DAT_0066dc37 == 4) {
        return 0;
    }
    if (MIXED(DAT_006b47ac) > 0x50) {
        return 1;
    }
    if (MIXED(DAT_006b47ac) < 0x1e) {
        return 1;
    }
    value = MIXED(DAT_006b479a);
    if (value < -0x5a) {
        value = 0xb4;
    }
    if (value < 0) {
        value = 0;
    }
    if (value < 0xa) {
        return 1;
    }
    if (value > 0xaa) {
        return 1;
    }
}
