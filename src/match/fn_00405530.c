// MATCH: exact
// Oracle function at virtual address 0x00405530.

extern int DAT_006dfb08;
extern int FUN_00405230();
extern int FUN_00405280();
extern int FUN_00405410();
extern int FUN_004054a0();

void FUN_00405530(int param_1, int param_2, int param_3, int param_4, int param_5)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    DAT_006dfb08 = param_5;
    if (param_4 == param_2) {
        if (param_3 < param_1) {
            _f.local_8 = param_1;
            param_1 = param_3;
            param_3 = _f.local_8;
        }
        FUN_00405230(param_1, param_2, param_3 - param_1);
    }
    else {
        if (param_3 == param_1) {
            if (param_4 < param_2) {
                _f.local_8 = param_2;
                param_2 = param_4;
                param_4 = _f.local_8;
            }
            FUN_00405280(param_1, param_2, param_4 - param_2);
        }
        else {
            if (param_4 < param_2) {
                _f.local_8 = param_2;
                param_2 = param_4;
                param_4 = _f.local_8;
                _f.local_8 = param_1;
                param_1 = param_3;
                param_3 = _f.local_8;
            }
            _f.local_4 = param_3 - param_1;
            _f.local_c = param_4 - param_2;
            if (_f.local_4 > 0) {
                if ((_f.local_c + 0) < _f.local_4) {
                    FUN_00405410(param_1, param_2, _f.local_4, _f.local_c, 1);
                }
                else {
                    FUN_004054a0(param_1, param_2, _f.local_4, _f.local_c, 1);
                }
            }
            else {
                _f.local_4 = -_f.local_4;
                if ((_f.local_c + 0) < _f.local_4) {
                    FUN_00405410(param_1, param_2, _f.local_4, _f.local_c, -1);
                }
                else {
                    FUN_004054a0(param_1, param_2, _f.local_4, _f.local_c, -1);
                }
            }
        }
    }
}
