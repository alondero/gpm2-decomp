// MATCH: exact
// Oracle function at virtual address 0x00411bf0.

extern int toupper();

void upper_case(int text)
{
#pragma pack(push, 1)
    struct {
        char letter;
        char pad_1[3];
    } _f;
#pragma pack(pop)

    while ((_f.letter = *(char *)(text)) != 0) {
        if ((unsigned char)_f.letter > 0x7f) {
            switch (_f.letter) {
            case -4:
                _f.letter = 0xdc;
                break;
            case -0x17:
                _f.letter = 0xc9;
                break;
            case -0x1c:
                _f.letter = 0xc4;
                break;
            case -0xa:
                _f.letter = 0xd6;
                break;
            }
            *(char *)(text) = _f.letter;
            text++;
        }
        else {
            *(char *)(text) = toupper(_f.letter);
            text++;
        }
    }
}
