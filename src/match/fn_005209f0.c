// MATCH: exact
// Oracle function at virtual address 0x005209f0.

extern int DAT_00638ba8;
extern unsigned char DAT_006510d1;
extern unsigned char DAT_0066dc37;
extern char DAT_0066dea0[];
extern char DAT_0066dea4[];
extern char DAT_0066dea8[];
extern char DAT_0066e4e0[];
extern int DAT_0066e50c;
extern int FUN_0052e690();

void FUN_005209f0(int param_1, int param_2, int param_3)
{
#pragma pack(push, 1)
    struct {
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_10 = -1;
    _f.local_c = param_3;
    if (param_2 != -1) {
        _f.local_10 = *(short *)(param_2 * 0x606 + DAT_00638ba8 + 0x24);
        _f.local_18 = *(short *)(param_2 * 0x606 + DAT_00638ba8 + 0x22);
    }
    if (param_1 != -1) {
        _f.local_14 = *(short *)(param_1 * 0x606 + DAT_00638ba8 + 0x24);
        _f.local_8 = *(short *)(param_1 * 0x606 + DAT_00638ba8 + 0x22);
    }
    if (DAT_0066dc37 == 5) {
        switch (param_3) {
        case 2:
        case 4:
        case 5:
        case 6:
            FUN_0052e690(5, param_1, param_2);
            _f.local_4 = 0;
            break;
        case 0x14:
            _f.local_4 = 0;
            FUN_0052e690(0xb, -1, -1);
            break;
        default:
            if (*(short *)(param_1 * 0x606 + DAT_00638ba8 + 6) == 0x82) {
                return;
            }
            else {
                switch (param_3) {
                case 7:
                    _f.local_4 = 1;
                    FUN_0052e690(4, param_1, param_2);
                    break;
                case 3:
                    _f.local_4 = 2;
                    break;
                case 8:
                    _f.local_4 = 1;
                    break;
                case 1:
                    FUN_0052e690(3, param_1, param_2);
                    _f.local_4 = 2;
                    break;
                case 0xa:
                    _f.local_4 = 2;
                    break;
                }
            }
        }
    }
    else {
        if (param_3 == 0x14) {
            _f.local_4 = 0;
            FUN_0052e690(0xb, -1, -1);
        }
        else {
            return;
        }
    }
    if (((param_2 == -1 && (param_1 == -1 || (1 << (char)_f.local_4 & *(unsigned char *)(DAT_0066e4e0 + param_1)) != 0)) || (param_2 != -1 && (1 << (char)_f.local_4 & *(unsigned char *)(DAT_0066e4e0 + param_2)) != 0) || param_3 == 0x14) && DAT_006510d1 != 9 && (DAT_006510d1 == 0 || DAT_006510d1 == 1 || DAT_006510d1 == 0xa || param_3 == 0x14)) {
        if (_f.local_c == 1 || _f.local_c == 0xa) {
            if (*(short *)(param_1 * 0x606 + DAT_00638ba8 + 6) == 0x86 || *(short *)(param_1 * 0x606 + DAT_00638ba8 + 6) == 0x84 || *(short *)(param_1 * 0x606 + DAT_00638ba8 + 6) == 0x85 || *(short *)(param_1 * 0x606 + DAT_00638ba8 + 6) == 0x82) {
                return;
            }
        }
        else {
            if ((_f.local_c == 7 || _f.local_c == 8) && *(unsigned char *)(param_1 * 0x606 + DAT_00638ba8 + 0x50d) == 0x64) {
                return;
            }
        }
        *(int *)(DAT_0066dea0 + (DAT_0066e50c << 4)) = param_3;
        *(int *)(DAT_0066dea4 + (DAT_0066e50c << 4)) = param_1;
        *(int *)(DAT_0066dea8 + (DAT_0066e50c << 4)) = param_2;
        DAT_0066e50c++;
    }
}
