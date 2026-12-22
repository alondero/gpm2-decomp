// MATCH: exact
// Oracle function at virtual address 0x00441380.

extern char DAT_00697430[];
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_0069d241[];
extern char DAT_006ac4e1[];
extern char DAT_006ad151[];
extern char DAT_006b3d31[];
extern int DAT_00715090;
extern int FUN_00406e20();
extern int FUN_00440210();
extern int FUN_00441290();
extern int FUN_00441650();
extern int FUN_004416b0();
extern int FUN_00441710();
extern int FUN_00441770();

void FUN_00441380(void)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (DAT_00715090) {
    case 0:
        switch (DAT_0069c998) {
        case 1:
            _f.local_4 = FUN_00441650(*(int *)DAT_00697430);
            *(char *)(DAT_006b3d31 + _f.local_4 * 0x4c) = *(char *)(DAT_006b3d31 + DAT_0069c99c * 0x4c);
            *(char *)(DAT_006b3d31 + DAT_0069c99c * 0x4c) = *(char *)DAT_00697430;
            break;
        case 2:
            _f.local_4 = FUN_004416b0(*(int *)DAT_00697430);
            *(char *)(DAT_006ac4e1 + _f.local_4 * 0x4c) = *(char *)(DAT_006ac4e1 + DAT_0069c99c * 0x4c);
            *(char *)(DAT_006ac4e1 + DAT_0069c99c * 0x4c) = *(char *)DAT_00697430;
            break;
        case 3:
            _f.local_4 = FUN_00441710(*(int *)DAT_00697430);
            *(char *)(DAT_006ad151 + _f.local_4 * 0x4c) = *(char *)(DAT_006ad151 + DAT_0069c99c * 0x4c);
            *(char *)(DAT_006ad151 + DAT_0069c99c * 0x4c) = *(char *)DAT_00697430;
            break;
        case 4:
            _f.local_4 = FUN_00441770(*(int *)DAT_00697430);
            *(char *)(DAT_0069d241 + _f.local_4 * 0x4e) = *(char *)(DAT_0069d241 + DAT_0069c99c * 0x4e);
            *(char *)(DAT_0069d241 + DAT_0069c99c * 0x4e) = *(char *)DAT_00697430;
            break;
        }
    case 1:
        FUN_00406e20(4);
        FUN_00440210(DAT_0069c998);
        return;
    default:
        _f.local_8 = *(int *)DAT_00697430;
        *(int *)DAT_00697430 = DAT_00715090 - 2;
        if (_f.local_8 != *(int *)DAT_00697430) {
            FUN_00441290(*(int *)DAT_00697430, 1);
            FUN_00441290(_f.local_8, 1);
        }
        return;
    }
}
