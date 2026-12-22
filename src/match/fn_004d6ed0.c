// MATCH: exact
// Oracle function at virtual address 0x004d6ed0.

extern int saved_screen;
extern int framebuffer;
extern double DAT_007140d8;
extern double DAT_007140e0;
extern double DAT_007140e8;
extern double DAT_007140f0;
extern double DAT_007140f8;
extern int FUN_0040fba0();
extern int show_area();
extern int wait_for_network();
extern int abs();
extern double acos();
extern double asin();
extern double cos();
extern double sin();
extern double sqrt();

void FUN_004d6ed0(void)
{
#pragma pack(push, 1)
    struct {
        int local_7c;
        int local_78;
        int local_74;
        int local_70;
        char local_6c[4];
        int local_68;
        char local_64[4];
        int local_60;
        char local_5c[4];
        int local_58;
        double local_54;
        char local_4c[4];
        int local_48;
        char local_44[4];
        int local_40;
        double local_3c;
        char local_34[4];
        int local_30;
        double local_2c;
        int local_24;
        double local_20;
        char local_18[4];
        int local_14;
        char local_10[4];
        int local_c;
        double local_8;
    } _f;
#pragma pack(pop)

    _f.local_24 = framebuffer;
    return;
    *(int *)_f.local_18 = 0;
    _f.local_14 = 0x40740000;
    *(int *)_f.local_34 = 0;
    _f.local_30 = 0x406b8000;
    *(int *)_f.local_6c = 0x31e32a1c;
    _f.local_68 = 0x404ca5dc;
    _f.local_78 = -0x6c5622db;
    _f.local_74 = 0x3f91df46;
    *(int *)_f.local_10 = 0;
    _f.local_c = 0;
    for (; *(double *)_f.local_10 < DAT_007140e8; *(double *)_f.local_10 = *(double *)_f.local_10 + DAT_007140e0) {
        FUN_0040fba0(0xa);
        _f.local_7c = 0;
        *(int *)_f.local_64 = 0;
        _f.local_60 = 0;
        for (; *(double *)_f.local_64 < DAT_007140f0; *(double *)_f.local_64 = *(double *)_f.local_64 + DAT_007140e0) {
            *(int *)_f.local_5c = 0;
            _f.local_58 = 0;
            for (; *(double *)_f.local_5c < DAT_007140f8; *(double *)_f.local_5c = *(double *)_f.local_5c + DAT_007140e0) {
                _f.local_20 = (double)abs((int)(*(double *)_f.local_5c - *(double *)_f.local_18));
                _f.local_54 = (double)abs((int)(*(double *)_f.local_64 - *(double *)_f.local_34));
                *(double *)_f.local_4c = _f.local_20 * (_f.local_20 + 0) + _f.local_54 * _f.local_54;
                *(double *)_f.local_4c = sqrt(*(int *)_f.local_4c, _f.local_48);
                *(double *)_f.local_44 = asin(_f.local_54 / *(double *)_f.local_4c);
                _f.local_3c = acos(_f.local_20 / *(double *)_f.local_4c);
                *(double *)_f.local_44 = *(double *)_f.local_10 * *(double *)_f.local_6c + *(double *)_f.local_44;
                _f.local_54 = sin(*(int *)_f.local_44, _f.local_40) * *(double *)_f.local_4c;
                _f.local_20 = cos(*(int *)_f.local_44, _f.local_40) * *(double *)_f.local_4c;
                _f.local_8 = _f.local_20 + *(double *)_f.local_18;
                _f.local_2c = (_f.local_54 + 0) + *(double *)_f.local_34;
                if (_f.local_8 < DAT_007140d8 || _f.local_2c < DAT_007140d8 || _f.local_8 > DAT_007140f8 || _f.local_2c > DAT_007140f0) {
                }
                else {
                    _f.local_70 = (int)_f.local_2c * 0x280;
                    _f.local_70 += (int)_f.local_8;
                    *(char *)(_f.local_70 * 1 + _f.local_24) = *(char *)(_f.local_7c + saved_screen);
                }
                _f.local_7c++;
            }
        }
        show_area(0, 0, 0x280, 0x1cc);
        wait_for_network(0xa);
    }
}
