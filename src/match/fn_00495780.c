// MATCH: exact
// Oracle function at virtual address 0x00495780.

extern char DAT_0069f050[];
extern char DAT_006b4794[];

int FUN_00495780(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = *(unsigned short *)(DAT_006b4794 + param_1 * 0x1b0 + param_2 * 0x90);
    _f.local_c = 0;
    _f.local_8 = 0;
    for (; _f.local_c < 9; _f.local_c++) {
        if ((_f.local_4 & 1 << (char)_f.local_c) != 0) {
            switch (_f.local_c) {
            case 0:
            case 8:
                _f.local_8 += *(unsigned char *)(DAT_0069f050 + _f.local_c + param_1 * 0xe78) / 0xa;
                break;
            }
        }
    }
    return _f.local_8;
}
