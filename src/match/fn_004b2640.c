// MATCH: exact
// Oracle function at virtual address 0x004b2640.

extern int strrchr();

void add_gps_extension(int text)
{
#pragma pack(push, 1)
    struct {
        int i;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = strrchr(text, 0x5c);
    _f.i = 0;
    _f.local_8 = _f.local_4;
    if (_f.local_8 == 0) {
    }
    else {
        _f.local_8++;
        for (_f.i = 0; _f.i < 8; _f.i++) {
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
