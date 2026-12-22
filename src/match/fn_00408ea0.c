// MATCH: exact
// Oracle function at virtual address 0x00408ea0.

extern int DAT_006dd4f4;
extern int DAT_006dfb08;
extern int DAT_006e5714;
extern int DAT_006e5718;
// Unused: the compiler orders the factors of a long product by where it has stored them, which these shift.
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;

void FUN_00408ea0(int param_1, char param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_1c;
        int local_18;
        int local_14;
        char local_10;
        char pad_1[3];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_c = DAT_006dd4f4;
    _f.local_8 = DAT_006e5714;
    _f.local_10 = param_2;
    param_1 += (int)((unsigned int)DAT_006dfb08 * param_3) * param_4;
    _f.local_c += DAT_006e5718 * 0x280 + DAT_006e5714;
    _f.local_4 = _f.local_c;
    for (_f.local_1c = 0; _f.local_1c < param_4; _f.local_1c++) {
        _f.local_14 = DAT_006e5714;
        for (_f.local_18 = 0; _f.local_18 < param_3 && _f.local_14 < 0x280; _f.local_18++) {
            if (*(unsigned char *)(param_1) == 0xf) {
                *(char *)(_f.local_c) = _f.local_10;
            }
            else {
                if (*(unsigned char *)(param_1) != 0) {
                    *(char *)(_f.local_c) = *(char *)(param_1);
                }
            }
            param_1++;
            _f.local_c++;
        }
        _f.local_c -= param_3;
        _f.local_c += 0x280;
    }
}
