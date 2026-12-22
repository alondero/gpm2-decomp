// MATCH: exact
// Oracle function at virtual address 0x0040d8d0.

extern int toupper();

int FUN_0040d8d0(char param_1, char param_2)
{
#pragma pack(push, 1)
    struct {
        int local_4;
    } _f;
#pragma pack(pop)

    if (param_2 == 4) {
        switch (toupper(param_1)) {
        case 0x32:
        case 0x43:
        case 0x47:
        case 0x48:
        case 0x4b:
        case 0x53:
        case 0x55:
        case 0x58:
        case 0x91:
        case 0x99:
            _f.local_4 = 0x10;
            break;
        case 0x42:
        case 0x44:
        case 0x4a:
        case 0x52:
        case 0x8e:
        case 0x8f:
        case 0xa5:
            _f.local_4 = 0xf;
            break;
        case 0x45:
        case 0x50:
            _f.local_4 = 0xe;
            break;
        case 0x46:
        case 0x4c:
        case 0x80:
        case 0x9a:
            _f.local_4 = 0xd;
            break;
        case 0x31:
        case 0x90:
        case 0xe1:
            _f.local_4 = 0xc;
            break;
        case 0x27:
        case 0x49:
            _f.local_4 = 5;
            break;
        case 0x20:
            _f.local_4 = 8;
            break;
        default:
            _f.local_4 = 0x11;
            break;
        }
    }
    return _f.local_4;
}
