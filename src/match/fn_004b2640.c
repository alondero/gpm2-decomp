// MATCH: exact
// Oracle function at virtual address 0x004b2640.

extern int strrchr();

void add_gps_extension(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = strrchr(param_1, 0x5c);
    _f.local_c = 0;
    _f.local_8 = _f.local_4;
    if (_f.local_8 == 0) {
    }
    else {
        _f.local_8++;
        for (_f.local_c = 0; _f.local_c < 8; _f.local_c++) {
            if (*(char *)(_f.local_8) == 0) {
                break;
            }
            if (*(char *)(_f.local_8) == 0x2e) {
                break;
            }
            _f.local_8++;
        }
        *(char *)(_f.local_8) = 0x2e;
        _f.local_8++;
        *(char *)(_f.local_8) = 0x47;
        _f.local_8++;
        *(char *)(_f.local_8) = 0x50;
        _f.local_8++;
        *(char *)(_f.local_8) = 0x53;
        _f.local_8++;
        *(char *)(_f.local_8) = 0;
    }
}
