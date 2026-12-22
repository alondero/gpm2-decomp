// MATCH: exact
// Oracle function at virtual address 0x004110d0.

extern int strlen();
extern int toupper();

int FUN_004110d0(int text)
{
#pragma pack(push, 1)
    struct {
        int i;
        unsigned char local_8;
        char pad_1[3];
        int text;
    } _f;
#pragma pack(pop)

    _f.local_8 = 1;
    _f.text = text;
    for (_f.i = 0; strlen(text) > _f.i; _f.i++) {
        if (_f.local_8 != 0) {
            *(char *)(_f.text) = toupper(*(char *)(_f.text));
            _f.local_8 = 0;
        }
        switch (*(char *)(_f.text)) {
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
        _f.text++;
    }
    return text;
}
