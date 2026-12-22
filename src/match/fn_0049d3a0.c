// MATCH: exact
// Oracle function at virtual address 0x0049d3a0.

extern int DAT_00638ba8;
extern char DAT_00645fca;
extern unsigned char DAT_0066dc37;
extern char DAT_0069eb3b[];
extern char DAT_006b479a[];
extern int FUN_00487130();
extern int FUN_005126f0();
extern int FUN_00527180();
extern int rand();

int FUN_0049d3a0(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (param_1) {
    case 6:
        _f.local_8 = 1;
        if (DAT_00645fca == 0) {
            _f.local_8 = 0x14;
        }
        else {
            if (DAT_00645fca == 1) {
                _f.local_8 = 3;
            }
        }
        if (param_2 != -1) {
            if (*(unsigned char *)(DAT_0069eb3b + *(short *)(param_2 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) != 1) {
                if (DAT_00645fca <= 1 && *(unsigned char *)(param_2 * 0x606 + DAT_00638ba8 + 0x21) >= 5) {
                    *(short *)(param_2 * 0x606 + DAT_00638ba8 + 0x78) = 1;
                }
            }
            else {
                if (FUN_00487130() != 6) {
                    FUN_005126f0(param_2, FUN_00527180(param_2), 0x65, 0);
                }
            }
        }
        break;
    case 8:
        _f.local_8 = 5;
        break;
    case 9:
        if (DAT_0066dc37 == 2) {
            _f.local_8 = 6;
        }
        else {
            _f.local_8 = 3;
        }
        break;
    case 0xa:
        _f.local_8 = 2;
        break;
    case 0xb:
        _f.local_8 = 1;
        break;
    case 7:
        _f.local_8 = 0xa;
        break;
    }
    if (param_2 != -1) {
        _f.local_4 = *(short *)(DAT_006b479a + *(unsigned char *)(param_2 * 0x606 + DAT_00638ba8 + 0x26) * 0x90 + *(short *)(param_2 * 0x606 + DAT_00638ba8 + 0x24) * 0x1b0);
        if (_f.local_4 < -0x5a) {
            _f.local_4 = 0xb4;
        }
        if (_f.local_4 < 0) {
            _f.local_4 = 0;
        }
        if (_f.local_4 < 0x5a) {
            if (rand() * 3 / 0x7fff == 0) {
                _f.local_8--;
            }
        }
        else {
            if (_f.local_4 > 0x5a && rand() * 3 / 0x7fff == 0) {
                _f.local_8++;
            }
        }
    }
    return _f.local_8;
}
