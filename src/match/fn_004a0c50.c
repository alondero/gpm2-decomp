// MATCH: exact
// Oracle function at virtual address 0x004a0c50.

extern int DAT_00638ba8;
extern short DAT_00638cf0;
extern short DAT_0066d40a;
extern unsigned char DAT_0066dc37;
extern short DAT_0067db2c;
extern int FUN_00405530();

void FUN_004a0c50(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_2c;
        int local_28;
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

    _f.local_28 = 0;
    _f.local_c = param_1 * 0x606 + DAT_00638ba8 + 0x82;
    _f.local_2c = param_1 * 0x606 + DAT_00638ba8 + 0x19a;
    if (DAT_0066d40a == 0 || *(unsigned char *)(param_1 * 0x606 + DAT_00638ba8 + 0x26) != DAT_0067db2c || *(short *)(param_1 * 0x606 + DAT_00638ba8 + 0x24) != DAT_00638cf0) {
    }
    else {
        if (DAT_0066dc37 == 5) {
            _f.local_8 = 1;
        }
        else {
            _f.local_8 = 0;
        }
        if (*(short *)(param_1 * 0x606 + DAT_00638ba8 + 0x1a) > _f.local_8) {
            _f.local_18 = 0x17;
            _f.local_14 = _f.local_18;
            _f.local_20 = 0x94;
            _f.local_24 = 0xb6;
            for (_f.local_28 = 0; _f.local_28 < 0xdc; _f.local_28++) {
                _f.local_1c = 0xb6 - (*(unsigned char *)(_f.local_2c) >> 1);
                _f.local_2c++;
                _f.local_1c = _f.local_1c < 0xaa ? _f.local_1c : 0xaa;
                _f.local_24 = _f.local_24 < 0xaa ? _f.local_24 : 0xaa;
                FUN_00405530(_f.local_18, _f.local_24, _f.local_14, _f.local_1c, 0x40);
                FUN_00405530(_f.local_18, _f.local_24 + 1, _f.local_14, _f.local_1c + 1, 0x40);
                _f.local_18 = _f.local_14;
                _f.local_14++;
                _f.local_24 = _f.local_1c;
            }
        }
        _f.local_2c = param_1 * 0x606 + DAT_00638ba8 + 0x19a;
        _f.local_18 = 0x17;
        _f.local_14 = _f.local_18;
        _f.local_20 = 0xb6;
        _f.local_24 = _f.local_20;
        _f.local_20 = 0xb6 - (*(unsigned char *)(param_1 * 0x606 + DAT_00638ba8 + 0x82) >> 1);
        _f.local_24 = (*(unsigned char *)(_f.local_2c) - *(unsigned char *)(_f.local_c) >> 3) + 0x94;
        for (_f.local_28 = 0; *(short *)(param_1 * 0x606 + DAT_00638ba8 + 0x80) > _f.local_28; _f.local_28++) {
            _f.local_1c = 0xb6 - (*(unsigned char *)(_f.local_c) >> 1);
            _f.local_1c = _f.local_1c < 0xaa ? _f.local_1c : 0xaa;
            _f.local_20 = _f.local_20 < 0xaa ? _f.local_20 : 0xaa;
            FUN_00405530(_f.local_18, _f.local_20, _f.local_14, _f.local_1c, 0x19);
            FUN_00405530(_f.local_18 + 1, _f.local_20, _f.local_14 + 1, _f.local_1c, 0x19);
            _f.local_20 = _f.local_1c;
            _f.local_c++;
            _f.local_18 = _f.local_14;
            _f.local_14++;
        }
        _f.local_c = param_1 * 0x606 + DAT_00638ba8 + 0x82;
        _f.local_2c = param_1 * 0x606 + DAT_00638ba8 + 0x19a;
        if (*(short *)(param_1 * 0x606 + DAT_00638ba8 + 0x1a) > _f.local_8) {
            _f.local_18 = 0x17;
            _f.local_14 = _f.local_18;
            for (_f.local_28 = 0; *(short *)(param_1 * 0x606 + DAT_00638ba8 + 0x80) > _f.local_28; _f.local_28++) {
                _f.local_10 = *(unsigned char *)(_f.local_2c);
                _f.local_4 = *(unsigned char *)(_f.local_c);
                _f.local_1c = (_f.local_10 - _f.local_4) / 8 + 0x94;
                _f.local_1c = _f.local_1c < 0xaa ? _f.local_1c : 0xaa;
                _f.local_24 = _f.local_24 < 0xaa ? _f.local_24 : 0xaa;
                FUN_00405530(_f.local_18, _f.local_24, _f.local_14, _f.local_1c, 0xe0);
                FUN_00405530(_f.local_18, _f.local_24 + 1, _f.local_14, _f.local_1c + 1, 0xe0);
                _f.local_24 = _f.local_1c;
                _f.local_2c++;
                _f.local_c++;
                _f.local_18 = _f.local_14;
                _f.local_14++;
            }
        }
    }
}
