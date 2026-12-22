// MATCH: exact
// Oracle function at virtual address 0x00409980.

extern char DAT_006ba800[];
extern char DAT_006bd6e0[];
extern int draw_picture();
// Unused: the compiler orders the factors of a long product by where it has stored them, which these shift.
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;

void FUN_00409980(int picture, int x, int y, int width, int height, int param_6, int param_7)
{
#pragma pack(push, 1)
    struct {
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
        int i;
        int j;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = param_6;
    _f.local_8 = (int)DAT_006ba800;
    _f.local_44 = 0;
    _f.local_40 = 0;
    _f.local_3c = 0x100;
    _f.local_38 = 0x400;
    _f.local_34 = 0x500;
    _f.local_30 = 0x600;
    _f.local_2c = 0x700;
    _f.local_28 = 0x800;
    _f.local_24 = 0x900;
    _f.local_20 = 0xc00;
    _f.local_1c = 0xd00;
    _f.local_18 = 0xe00;
    _f.local_14 = 0xf00;
    _f.local_48 = (int)&_f.local_44;
    _f.local_4 += picture * width * height;
    for (_f.i = 0; _f.i < height; _f.i++) {
        for (_f.j = 0; _f.j < width; _f.j++) {
            if (*(unsigned char *)(_f.local_4) <= 6 && *(unsigned char *)(_f.local_4) != 0) {
                *(char *)(_f.local_8) = *(char *)(DAT_006bd6e0 + *(int *)(_f.local_48 + *(unsigned char *)(_f.local_4) * 4) + param_7);
            }
            else {
                *(char *)(_f.local_8) = *(char *)(_f.local_4);
            }
            _f.local_4++;
            _f.local_8++;
        }
    }
    draw_picture(0, x, y, width, height, (int)DAT_006ba800);
}
