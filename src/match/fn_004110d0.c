// MATCH: exact
// Oracle function at virtual address 0x004110d0.

extern int strlen();
extern int toupper();

int FUN_004110d0(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        unsigned char local_8;
        char pad_1[3];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = 1;
    _f.local_4 = param_1;
    for (_f.local_c = 0; strlen(param_1) > _f.local_c; _f.local_c++) {
        if (_f.local_8 != 0) {
            *(char *)(_f.local_4) = toupper(*(char *)(_f.local_4));
            _f.local_8 = 0;
        }
        switch (*(char *)(_f.local_4)) {
        case 0x20:
        case 0x2a:
        case 0x2c:
        case 0x2e:
        case 0x3a:
        case 0x3b:
            _f.local_8 = 1;
            break;
        default:
            break;
        }
        _f.local_4++;
    }
    return param_1;
}
