// MATCH: exact
// Oracle function at virtual address 0x004d6340.

extern int DAT_0057b2e6;
extern int DAT_0057b2ea;
extern int DAT_005c9490;
extern char DAT_0069e0f0[];
extern char DAT_0069eb30[];
extern char DAT_006dd4f8;
extern int FUN_004039a0();
extern int FUN_0044d6a0();
extern int FUN_0049d850();

void FUN_004d6340(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    return;
    _f.local_4 = 0x14;
    _f.local_8 = 0x190;
    FUN_0049d850(0, 0x190, 0x27e, 0x26);
    for (_f.local_c = 0; (DAT_0057b2ea + 0) > _f.local_c; _f.local_c++) {
        if ((DAT_0057b2e6 + 0) == _f.local_c) {
            DAT_006dd4f8 = 0xe0;
        }
        else {
            DAT_006dd4f8 = 0x19;
        }
        FUN_004039a0((int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + _f.local_c * 0xe78) * 0x14), _f.local_4, _f.local_8, 0);
        if (_f.local_c == DAT_005c9490) {
            FUN_004039a0("IT!", _f.local_4 + 0xc8, _f.local_8, 0);
        }
        _f.local_8 += 0x14;
        if (_f.local_c == 1) {
            _f.local_4 = 0x140;
            _f.local_8 = 0x190;
        }
    }
    if (param_1 != 0) {
        FUN_0044d6a0(0, 0x190, 0x280, 0x28);
    }
}
