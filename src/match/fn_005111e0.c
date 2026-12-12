// MATCH: exact
// Oracle function at virtual address 0x005111e0. Workflow: docs/MATCHING.md

extern unsigned char *DAT_00638ba8;
extern unsigned char DAT_006b4780[];
extern unsigned char DAT_0069eb3b[];
extern short DAT_0069cefa;
char FUN_0051f8a0();

int FUN_005111e0(int car)
{
    struct {
        int second;
        unsigned char *row;
        int diff;
        int byte;
        int first;
    } f;

    f.first = *(short *)(DAT_00638ba8 + car * 0x606 + 0x22);
    f.second = *(short *)(DAT_00638ba8 + car * 0x606 + 0x24);
    f.byte = DAT_00638ba8[car * 0x606 + 0x26];
    f.row = &DAT_006b4780[(f.second + 0) * 432 + f.byte * 144];
    if (DAT_0069eb3b[f.second * 3704] != 1) {
        return 0;
    }
    if (FUN_0051f8a0(car) == 1) {
        return 0x1f4;
    }
    f.diff = *(short *)(f.row + 0x74) - DAT_0069cefa;
    if (f.diff > 0xc8) {
        return f.diff / 10 + 0x96;
    }
    return 0;
}
