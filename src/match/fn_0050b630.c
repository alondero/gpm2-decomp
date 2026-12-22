// MATCH: exact
// Oracle function at virtual address 0x0050b630.

extern int graphics_buffer;
extern int draw_picture();
extern int upper_case();
extern int strcpy();

void FUN_0050b630(int text, int x, int y)
{
#pragma pack(push, 1)
    struct {
        int local_34;
        char text[40];
        char picture;
        char pad_1[3];
        int text_2;
    } _f;
#pragma pack(pop)

    strcpy((int)_f.text, text);
    upper_case((int)_f.text);
    _f.text_2 = (int)_f.text;
    while ((_f.picture = *(char *)(_f.text_2++)) != 0) {
        switch ((unsigned char)_f.picture) {
        case 0x57:
            _f.local_34 = 0x14;
            break;
        case 0x4d:
        case 0x58:
            _f.local_34 = 0x13;
            break;
        case 0x59:
            _f.local_34 = 0x12;
            break;
        case 0x34:
        case 0x41:
            _f.local_34 = 0x11;
            break;
        case 0x4a:
        case 0x4b:
        case 0x4e:
            _f.local_34 = 0x10;
            break;
        case 0x52:
        case 0x56:
        case 0x5a:
            _f.local_34 = 0xf;
            break;
        case 0x4f:
        case 0x51:
        case 0x54:
            _f.local_34 = 0xe;
            break;
        case 0xf3:
            _f.picture = 0x4f;
            _f.local_34 = 0xe;
            break;
        case 0x45:
        case 0xe9:
            _f.picture = 0x45;
        case 0x46:
        case 0x4c:
            _f.local_34 = 0xb;
            break;
        case 0x31:
            _f.local_34 = 8;
            break;
        case 0x2d:
        case 0x49:
            _f.local_34 = 6;
            break;
        case -0x24:
            _f.picture = 0x55;
            _f.local_34 = 0xd;
            break;
        case 0x20:
            _f.local_34 = 0xa;
            break;
        default:
            _f.local_34 = 0xd;
        }
        if (_f.picture >= 0x41) {
            _f.picture = _f.picture - 0x41;
        }
        else {
            if (_f.picture >= 0x30 && _f.picture <= 0x39) {
                _f.picture = _f.picture - 0x16;
            }
            else {
                _f.picture = 0x24;
            }
        }
        draw_picture(_f.picture, x, y, 0x14, 0x10, graphics_buffer);
        x += _f.local_34;
    }
}
