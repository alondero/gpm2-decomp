// MATCH: exact
// Oracle function at virtual address 0x00408860.

extern char driver_names[];
extern char DAT_006b3940[];

int driver_name_from_byte(char param_1)
{
#pragma pack(push, 1)
    struct {
        char local_4;
        char pad_1[3];
    } _f;
#pragma pack(pop)

    _f.local_4 = param_1;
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
            return (int)(driver_names + _f.local_4 * 0x15);
        }
    }
}
