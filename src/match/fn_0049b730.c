// MATCH: exact
// Oracle function at virtual address 0x0049b730.

extern int DAT_00638ba8;
extern short DAT_00645dd8;
extern short DAT_0066d26a;
extern int FUN_00403710();

char FUN_0049b730(int param_1, int param_2, int param_3)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = 3;
    if (*(short *)(param_1 * 0x606 + DAT_00638ba8 + 6) == 0x8c || *(short *)(param_1 * 0x606 + DAT_00638ba8 + 6) == 0x80) {
        return 0;
    }
    switch (*(short *)(param_1 * 0x606 + DAT_00638ba8 + 0xa)) {
    case 2:
        param_2 -= _f.local_4;
    case 0:
    case 1:
    case 0xf:
        param_3 += _f.local_4;
        break;
    case 6:
        param_2 -= _f.local_4;
    case 7:
    case 8:
    case 9:
        param_3 -= _f.local_4;
        break;
    case 0xa:
        param_3 -= _f.local_4;
    case 3:
    case 4:
    case 5:
        param_2 -= _f.local_4;
        break;
    case 0xe:
        param_3 += _f.local_4;
    case 0xb:
    case 0xc:
    case 0xd:
        param_2 += _f.local_4;
        break;
    }
    if (param_2 < 0) {
        param_2 = 0;
    }
    if (param_3 < 0) {
        param_3 = 0;
    }
    if (param_2 > 0x27e) {
        param_2 = 0x27e;
    }
    if (param_3 > 0x1b7) {
        param_3 = 0x1b7;
    }
    for (_f.local_8 = 0; (DAT_0066d26a + 0) > _f.local_8; _f.local_8++) {
        if (*(unsigned char *)(_f.local_8 * 0x606 + DAT_00638ba8 + 0x514) >= 8) {
            continue;
        }
        if (*(short *)(_f.local_8 * 0x606 + DAT_00638ba8 + 6) == 0xf) {
            continue;
        }
        if (*(short *)(_f.local_8 * 0x606 + DAT_00638ba8 + 6) == 0x87) {
            continue;
        }
        if (*(short *)(_f.local_8 * 0x606 + DAT_00638ba8 + 6) == 0x82) {
            continue;
        }
        if (*(short *)(_f.local_8 * 0x606 + DAT_00638ba8 + 6) == 0x8d) {
            continue;
        }
        if (*(short *)(_f.local_8 * 0x606 + DAT_00638ba8 + 6) == 0x85) {
            continue;
        }
        if (*(short *)(_f.local_8 * 0x606 + DAT_00638ba8 + 6) == 0x13) {
            continue;
        }
        if (*(short *)(_f.local_8 * 0x606 + DAT_00638ba8 + 6) == 0x8e) {
            continue;
        }
        if (((&param_1)[0] + 0) == _f.local_8) {
            continue;
        }
        if (*(unsigned char *)(_f.local_8 * 0x606 + DAT_00638ba8 + 0x18) != 0) {
            continue;
        }
        if (FUN_00403710(*(short *)(_f.local_8 * 0x606 + DAT_00638ba8), *(short *)(_f.local_8 * 0x606 + DAT_00638ba8 + 2), param_2, param_3, 5) == 1) {
            DAT_00645dd8 = _f.local_8;
            return 1;
        }
    }
    return 0;
}
