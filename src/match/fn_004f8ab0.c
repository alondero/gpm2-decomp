// MATCH: exact
// Oracle function at virtual address 0x004f8ab0.

extern char DAT_0058ab30[];
extern int DAT_005b0204;
extern int memcpy();

int FUN_004f8ab0(int kind, int buffer)
{
#pragma pack(push, 1)
    struct {
        int i;
        int result;
    } _f;
#pragma pack(pop)

    _f.result = DAT_005b0204;
    for (_f.i = 0; ((&DAT_005b0204)[0] + 0) > _f.i; _f.i++) {
        if (*(int *)(DAT_0058ab30 + _f.i * 0x14) == kind) {
            _f.result = _f.i;
            break;
        }
    }
    *(int *)(DAT_0058ab30 + _f.result * 0x14) = kind;
    memcpy((int)(DAT_0058ab30 + _f.result * 0x14 + 4), buffer, 0x10);
    if (((&DAT_005b0204)[0] + 0) == _f.result) {
        DAT_005b0204++;
        if (DAT_005b0204 == 7) {
            DAT_005b0204 = 0;
        }
    }
    return _f.result;
}
