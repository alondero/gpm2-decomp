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
        int roll;
        int roll_2;
        int i;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int roll_3;
    } _f;
#pragma pack(pop)

    _f.local_18 = 6;
    _f.local_14 = 5;
    _f.local_10 = 4;
    _f.local_c = 5;
    _f.local_8 = 6;
    for (_f.i = 0; _f.i < 0x1a; _f.i++) {
        do {
            _f.roll = rand() * 5 / 0x7fff;
        } while (*(int *)((char *)&_f.local_18 + _f.roll * 4) == 0);
        (*(int *)((char *)&_f.local_18 + _f.roll * 4))--;
        _f.roll_2 = rand() * 3 / 0x7fff - 1;
        _f.roll_3 = rand() * 3 / 0x7fff - 1;
        switch (_f.roll) {
        case 0:
            *(short *)(DAT_006b2e3a + _f.i * 0x1a) = _f.roll_2 + 5;
            *(short *)(DAT_006b2e3c + _f.i * 0x1a) = _f.roll_3 + 0xd;
            break;
        case 1:
            *(short *)(DAT_006b2e3a + _f.i * 0x1a) = _f.roll_2 + 3;
            *(short *)(DAT_006b2e3c + _f.i * 0x1a) = _f.roll_3 + 0xb;
            break;
        case 2:
            *(short *)(DAT_006b2e3a + _f.i * 0x1a) = _f.roll_2 + 7;
            *(short *)(DAT_006b2e3c + _f.i * 0x1a) = _f.roll_3 + 7;
            break;
        case 3:
            *(short *)(DAT_006b2e3a + _f.i * 0x1a) = _f.roll_2 + 0xa;
            *(short *)(DAT_006b2e3c + _f.i * 0x1a) = _f.roll_3 + 5;
            break;
        default:
            *(short *)(DAT_006b2e3a + _f.i * 0x1a) = _f.roll_2 + 0xd;
            *(short *)(DAT_006b2e3c + _f.i * 0x1a) = _f.roll_3 + 2;
            _f.roll = 4;
            break;
        }
        *(short *)(DAT_006b2e40 + _f.i * 0x1a) = _f.roll;
    }
}
