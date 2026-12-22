// MATCH: exact
// Oracle function at virtual address 0x004087b0.

extern char DAT_006adb20[];
extern char DAT_006b1620[];
extern char DAT_006b3940[];

int FUN_004087b0(int param_1)
{
#pragma pack(push, 1)
    struct {
        char local_4;
        char pad_1[3];
    } _f;
#pragma pack(pop)

    _f.local_4 = *(char *)(DAT_006adb20 + param_1 * 0xae);
    if (_f.local_4 < 0) {
        _f.local_4 = -_f.local_4;
        _f.local_4--;
        return (int)(DAT_006b3940 + _f.local_4 * 0x14);
    }
    else {
        if (_f.local_4 > 0x4e) {
            _f.local_4 = 0xff - _f.local_4;
            return (int)(DAT_006b3940 + _f.local_4 * 0x14);
        }
        else {
            return (int)(DAT_006b1620 + _f.local_4 * 0x15);
        }
    }
}
