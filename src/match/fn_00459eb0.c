// MATCH: exact
// Oracle function at virtual address 0x00459eb0.

extern char DAT_0069def4[];
extern char DAT_0069eb35[];
extern char DAT_006b2254[];
extern char DAT_006b4780[];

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

    _f.local_8 = (int)(DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90);
    _f.local_4 = *(short *)(DAT_006b2254 + *(unsigned char *)(_f.local_8) * 6);
    _f.local_4 += *(short *)(DAT_006b2254 + (*(unsigned char *)(_f.local_8 + 1) + 0x10) * 6);
    _f.local_4 += *(short *)(DAT_006b2254 + (*(unsigned char *)(_f.local_8 + 2) + 0x20) * 6);
    _f.local_4 += *(short *)(DAT_006b2254 + (*(unsigned char *)(_f.local_8 + 3) + 0x30) * 6);
    _f.local_4 += *(short *)(DAT_006b2254 + (*(unsigned char *)(_f.local_8 + 4) + 0x40) * 6);
    _f.local_4 += *(short *)(DAT_006b2254 + (*(unsigned char *)(_f.local_8 + 5) + 0x50) * 6);
    _f.local_4 += *(short *)(DAT_006b2254 + (*(unsigned char *)(_f.local_8 + 6) + 0x60) * 6);
    _f.local_4 += *(short *)(DAT_006b2254 + (*(unsigned char *)(_f.local_8 + 0xa) + 0xa0) * 6);
    _f.local_4 += *(short *)(DAT_006b2254 + (*(unsigned char *)(_f.local_8 + 7) + 0x80) * 6);
    _f.local_4 += *(short *)(DAT_006b2254 + (*(unsigned char *)(_f.local_8 + 8) + 0x70) * 6);
    _f.local_4 += *(short *)(DAT_006b2254 + (*(unsigned char *)(_f.local_8 + 9) + 0x90) * 6);
    _f.local_4 += *(short *)(DAT_006b2254 + (*(unsigned char *)(_f.local_8 + 0xc) + 0xc0) * 6);
    _f.local_4 += *(short *)(DAT_006b2254 + (*(unsigned char *)(_f.local_8 + 0xb) + 0xb0) * 6);
    _f.local_4 += *(short *)(DAT_006b2254 + (*(unsigned char *)(_f.local_8 + 0xd) + 0xd0) * 6);
    _f.local_4 += *(short *)(DAT_006b2254 + (*(unsigned char *)(_f.local_8 + 0xe) + 0xe0) * 6);
    _f.local_4 += *(short *)(DAT_006b2254 + (*(unsigned char *)(_f.local_8 + 0xf) + 0xf0) * 6);
    _f.local_4 += *(short *)(DAT_006b2254 + (*(unsigned char *)(_f.local_8 + 0x10) + 0x100) * 6);
    _f.local_4 += *(short *)(DAT_006b2254 + (*(unsigned char *)(_f.local_8 + 0x11) + 0x110) * 6);
    _f.local_4 += *(short *)(DAT_006b2254 + (*(unsigned char *)(_f.local_8 + 0x12) + 0x120) * 6);
    _f.local_4 += *(short *)(_f.local_8 + 0x76);
    _f.local_4 += *(short *)(DAT_0069def4 + (*(unsigned char *)(DAT_0069eb35 + param_1 * 0xe78) << 5));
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
