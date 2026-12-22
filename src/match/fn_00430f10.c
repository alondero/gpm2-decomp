// MATCH: exact
// Oracle function at virtual address 0x00430f10.

extern unsigned char DAT_006b2e34;
extern unsigned char DAT_006b2e36;
extern unsigned char DAT_006b2e40;
extern unsigned char DAT_006b2e42;
extern unsigned char DAT_006b2e46;
extern unsigned int DAT_0071625c;
extern unsigned int _DAT_0069cec0;

void FUN_00430f10(void)
{
    struct {
        int index;
        unsigned char *values [5];
    } s;

    s.index = 0;
    s.values[0] = (unsigned char *)0xcdfe60;
    s.values[1] = (unsigned char *)0x895440;
    s.values[2] = (unsigned char *)0x5b8d80;
    s.values[3] = (unsigned char *)0x2625a0;
    s.values[4] = (unsigned char *)0xb71b0;
    _DAT_0069cec0 = (DAT_0071625c / 100) * 0x55;
    for (s.index = 0; s.index < 0x1a; s.index = s.index + 1) {
        *(unsigned short *)(&DAT_006b2e34 + s.index * 0x1a) = 0xe;
        *(unsigned int *)(&DAT_006b2e36 + s.index * 0x1a) = 0;
        *(unsigned char **)(&DAT_006b2e46 + s.index * 0x1a) =
            s.values[*(short *)(&DAT_006b2e40 + s.index * 0x1a)];
        *(unsigned int *)(&DAT_006b2e42 + s.index * 0x1a) =
            *(unsigned int *)(&DAT_006b2e46 + s.index * 0x1a);
    }
}
