// MATCH: exact
// Oracle function at virtual address 0x00522ac0.

extern int DAT_00638ba8;
extern char DAT_006dace0[];
extern int DAT_006f7348;
extern char DAT_0071c320[];
extern char DAT_0071c324[];
extern char DAT_0071c328[];
extern int FUN_00522750();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int abs();
extern int sprintf();
extern int strchr();
extern int strcpy();
struct block_12 { char bytes[12]; };

int FUN_00522ac0(int param_1, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_28;
        int local_24;
        char local_20[12];
        int local_14;
        int local_10;
        short local_c;
        char pad_1[2];
        short local_8;
        short local_6;
        short local_4;
        char pad_2[1];
        unsigned char local_1;
    } _f;
#pragma pack(pop)

    _f.local_14 = 0;
    *(struct block_12 *)&_f.local_c = *(struct block_12 *)(FUN_00522750((int)_f.local_20, param_1, param_2));
    if (_f.local_c == -1) {
        _f.local_10 = *(unsigned char *)(param_1 * 0x606 + DAT_00638ba8 + 0x21) - *(unsigned char *)(param_2 * 0x606 + DAT_00638ba8 + 0x21);
        if (_f.local_10 != 0) {
            LoadStringA(DAT_006f7348, 0x12e0, (int)DAT_006dace0, 0xff);
            _f.local_24 = (int)DAT_006dace0;
            sprintf(param_3, _f.local_24, abs(_f.local_10));
        }
        else {
            LoadStringA(DAT_006f7348, 0x2672, (int)DAT_006dace0, 0xff);
            _f.local_28 = (int)DAT_006dace0;
            strcpy(param_3, _f.local_28);
        }
    }
    else {
        if ((param_4 & 1) != 0) {
            if (_f.local_1 != 0 && param_2 != param_1) {
                strcpy(param_3, (int)DAT_0071c320);
            }
            else {
                if (_f.local_1 == 0) {
                    strcpy(param_3, (int)DAT_0071c324);
                }
            }
        }
        else {
            *(char *)(param_3) = 0;
        }
        sprintf(strchr(param_3, 0), (int)DAT_0071c328, _f.local_8, _f.local_6, _f.local_4);
        _f.local_14 = 1;
    }
    return _f.local_14;
}
