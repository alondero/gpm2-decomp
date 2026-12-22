// MATCH: exact
// Oracle function at virtual address 0x00409670.

extern int saved_screen;
extern char DAT_006ba800[];
extern char DAT_006bd6e0[];
extern int draw_picture();
extern int palette_is_black();

void FUN_00409670(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
#pragma pack(push, 1)
    struct {
        int local_4c;
        int local_48;
        int local_44;
        int local_40;
        int local_3c;
        int local_38;
        int local_34;
        int local_30;
        int local_2c;
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = saved_screen;
    _f.local_4 = param_6;
    _f.local_c = (int)DAT_006ba800;
    _f.local_48 = 0;
    _f.local_44 = 0;
    _f.local_40 = 0x100;
    _f.local_3c = 0x400;
    _f.local_38 = 0x500;
    _f.local_34 = 0x600;
    _f.local_30 = 0x700;
    _f.local_2c = 0x800;
    _f.local_28 = 0x900;
    _f.local_24 = 0xc00;
    _f.local_20 = 0xd00;
    _f.local_1c = 0xe00;
    _f.local_18 = 0xf00;
    _f.local_4c = (int)&_f.local_48;
    _f.local_8 += param_3 * 0x280 + param_2;
    _f.local_4 += param_5 * param_4 * param_1;
    if (palette_is_black() != 0) {
        _f.local_4c = (int)&_f.local_30;
    }
    for (_f.local_14 = 0; _f.local_14 < param_5; _f.local_14++) {
        for (_f.local_10 = 0; _f.local_10 < param_4; _f.local_10++) {
            if (*(unsigned char *)(_f.local_4) <= 6 && *(unsigned char *)(_f.local_4) != 0) {
                *(char *)(_f.local_c) = *(char *)(DAT_006bd6e0 + *(unsigned char *)(_f.local_8) + param_7);
            }
            else {
                *(char *)(_f.local_c) = *(char *)(_f.local_4);
            }
            _f.local_8++;
            _f.local_4++;
            _f.local_c++;
        }
        _f.local_8 += 0x280;
        _f.local_8 -= param_4;
    }
    draw_picture(0, param_2, param_3, param_4, param_5, (int)DAT_006ba800);
}
