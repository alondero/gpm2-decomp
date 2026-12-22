// MATCH: exact
// Oracle function at virtual address 0x00431200.

extern char DAT_006b2e3a[];
extern char DAT_006b2e3c[];
extern char DAT_006b2e40[];
extern int rand();

void FUN_00431200(void)
{
#pragma pack(push, 1)
    struct {
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_18 = 6;
    _f.local_14 = 5;
    _f.local_10 = 4;
    _f.local_c = 5;
    _f.local_8 = 6;
    for (_f.local_1c = 0; _f.local_1c < 0x1a; _f.local_1c++) {
        do {
            _f.local_24 = rand() * 5 / 0x7fff;
        } while (*(int *)((char *)&_f.local_18 + _f.local_24 * 4) == 0);
        (*(int *)((char *)&_f.local_18 + _f.local_24 * 4))--;
        _f.local_20 = rand() * 3 / 0x7fff - 1;
        _f.local_4 = rand() * 3 / 0x7fff - 1;
        switch (_f.local_24) {
        case 0:
            *(short *)(DAT_006b2e3a + _f.local_1c * 0x1a) = _f.local_20 + 5;
            *(short *)(DAT_006b2e3c + _f.local_1c * 0x1a) = _f.local_4 + 0xd;
            break;
        case 1:
            *(short *)(DAT_006b2e3a + _f.local_1c * 0x1a) = _f.local_20 + 3;
            *(short *)(DAT_006b2e3c + _f.local_1c * 0x1a) = _f.local_4 + 0xb;
            break;
        case 2:
            *(short *)(DAT_006b2e3a + _f.local_1c * 0x1a) = _f.local_20 + 7;
            *(short *)(DAT_006b2e3c + _f.local_1c * 0x1a) = _f.local_4 + 7;
            break;
        case 3:
            *(short *)(DAT_006b2e3a + _f.local_1c * 0x1a) = _f.local_20 + 0xa;
            *(short *)(DAT_006b2e3c + _f.local_1c * 0x1a) = _f.local_4 + 5;
            break;
        default:
            *(short *)(DAT_006b2e3a + _f.local_1c * 0x1a) = _f.local_20 + 0xd;
            *(short *)(DAT_006b2e3c + _f.local_1c * 0x1a) = _f.local_4 + 2;
            _f.local_24 = 4;
            break;
        }
        *(short *)(DAT_006b2e40 + _f.local_1c * 0x1a) = _f.local_24;
    }
}
