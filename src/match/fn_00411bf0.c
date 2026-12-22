// MATCH: exact
// Oracle function at virtual address 0x00411bf0.

extern int toupper();

void FUN_00411bf0(int param_1)
{
#pragma pack(push, 1)
    struct {
        char local_4;
        char pad_1[3];
    } _f;
#pragma pack(pop)

    while ((_f.local_4 = *(char *)(param_1)) != 0) {
        if ((unsigned char)_f.local_4 > 0x7f) {
            switch (_f.local_4) {
            case -4:
                _f.local_4 = 0xdc;
                break;
            case -0x17:
                _f.local_4 = 0xc9;
                break;
            case -0x1c:
                _f.local_4 = 0xc4;
                break;
            case -0xa:
                _f.local_4 = 0xd6;
                break;
            }
            *(char *)(param_1) = _f.local_4;
            param_1++;
        }
        else {
            *(char *)(param_1) = toupper(_f.local_4);
            param_1++;
        }
    }
}
