// MATCH: exact
// Oracle function at virtual address 0x004a10c0.

extern int DAT_00638ba8;
extern short DAT_00645d00;
extern short DAT_0066d40a;
extern unsigned char DAT_0066dc37;
extern int FUN_00405530();
extern int FUN_004f58c0();
extern int FUN_004f7450();
extern int FUN_004f86d0();
extern int FUN_004f8830();
extern int rand();

void FUN_004a10c0(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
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

    _f.local_14 = param_1 * 0x606 + DAT_00638ba8 + 0x80;
    _f.local_8 = *(short *)(_f.local_14) + param_1 * 0x606 + DAT_00638ba8 + 0x82;
    _f.local_20 = *(short *)(_f.local_14) + param_1 * 0x606 + DAT_00638ba8 + 0x19a;
    if (*(short *)(_f.local_14) >= 0xdc) {
    }
    else {
        if (DAT_0066dc37 == 5) {
            _f.local_4 = 1;
        }
        else {
            _f.local_4 = 0;
        }
        param_2 -= rand() * 0x258 / 0x7fff;
        param_2 = param_2 / 0x64;
        if (param_2 > 0xff) {
            param_2 = 0xff;
        }
        if (param_2 < 0) {
            param_2 = 0;
        }
        *(char *)(*(short *)(_f.local_14) + param_1 * 0x606 + DAT_00638ba8 + 0x82) = (char)param_2;
        *(char *)(*(short *)(_f.local_14) + param_1 * 0x606 + DAT_00638ba8 + 0x2b2) = *(char *)(param_1 * 0x606 + DAT_00638ba8 + 0x28);
        if (DAT_0066d40a == 0) {
            return;
        }
        else {
            if (DAT_00645d00 == param_1) {
                _f.local_c = FUN_004f58c0(3);
                if (_f.local_c != -1) {
                    FUN_004f86d0(_f.local_c);
                    _f.local_18 = *(short *)(_f.local_14) + 0x17;
                    if (*(short *)(_f.local_14) != 0) {
                        _f.local_1c = 0xb6 - (*(unsigned char *)(_f.local_8 - 1) >> 1);
                    }
                    else {
                        _f.local_1c = 0xb6;
                    }
                    _f.local_10 = 0xb6 - (*(unsigned char *)(_f.local_8) >> 1);
                    _f.local_1c = _f.local_1c < 0xaa ? _f.local_1c : 0xaa;
                    _f.local_10 = _f.local_10 < 0xaa ? _f.local_10 : 0xaa;
                    FUN_00405530(_f.local_18, _f.local_1c, _f.local_18 + 1, _f.local_10, 0x19);
                    FUN_00405530(_f.local_18 + 1, _f.local_1c, _f.local_18 + 2, _f.local_10, 0x19);
                    if (*(short *)(param_1 * 0x606 + DAT_00638ba8 + 0x1a) > _f.local_4) {
                        if (*(short *)(_f.local_14) != 0) {
                            _f.local_1c = (*(unsigned char *)(_f.local_20 - 1) - *(unsigned char *)(_f.local_8 - 1) >> 3) + 0x94;
                        }
                        else {
                            _f.local_1c = 0x94;
                        }
                        _f.local_10 = (*(unsigned char *)(_f.local_20) - *(unsigned char *)(_f.local_8) >> 3) + 0x94;
                        _f.local_1c = _f.local_1c < 0xaa ? _f.local_1c : 0xaa;
                        _f.local_10 = _f.local_10 < 0xaa ? _f.local_10 : 0xaa;
                        FUN_00405530(_f.local_18, _f.local_1c, _f.local_18 + 1, _f.local_10, 0xe0);
                        FUN_00405530(_f.local_18, _f.local_1c + 1, _f.local_18 + 1, _f.local_10 + 1, 0xe0);
                    }
                    FUN_004f7450();
                    FUN_004f8830();
                }
            }
        }
    }
}
