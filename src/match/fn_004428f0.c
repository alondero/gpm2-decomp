// MATCH: exact
// Oracle function at virtual address 0x004428f0.

extern unsigned char DAT_006973d8;
extern int framebuffer;
extern int FUN_0043dc10();
extern int show_area();

void FUN_004428f0(int redraw)
{
#pragma pack(push, 1)
    struct {
        int i;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int j;
        int screen;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = DAT_006973d8;
    _f.local_14 = _f.local_8 % 5 * 0x51 + 0x21;
    _f.local_18 = (_f.local_8 / 5 & 3) * 0x64 + 0x32;
    _f.local_20 = 0;
    _f.screen = framebuffer;
    _f.local_1c = _f.local_18 * 0x280 + _f.local_14;
    FUN_0043dc10(_f.local_14 - 4, _f.local_18 - 4, 0x48, 0x48, 0xb);
    FUN_0043dc10(_f.local_14 - 2, _f.local_18 - 2, 0x44, 0x44, 0xb);
    FUN_0043dc10(_f.local_14 - 1, _f.local_18 - 1, 0x42, 0x42, 0xa);
    FUN_0043dc10(_f.local_14 - 3, _f.local_18 - 3, 0x46, 0x46, 0xa);
    _f.local_4 = _f.local_1c * 1 + _f.screen;
    for (_f.i = 0; _f.i < 0x40; _f.i++) {
        for (_f.j = 0; _f.j < 0x40; _f.j++) {
            if (*(unsigned char *)(_f.local_4) == 0x23) {
                *(char *)(_f.local_4) = 0xb;
            }
            _f.local_4++;
        }
        _f.local_4 -= 0x40;
        _f.local_4 += 0x280;
    }
    if (redraw != 0) {
        show_area(_f.local_14 - 4, _f.local_18 - 4, 0x48, 0x48);
    }
}
