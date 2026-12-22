// MATCH: exact
// Oracle function at virtual address 0x0040ac00.

extern int mouse_x;
extern int mouse_y;
extern char DAT_006dc708;
extern int DAT_006e89f0;
extern int DAT_006f7340;
extern char DAT_006f737c;
extern char DAT_00713d50[];
extern char DAT_00713d54[];
extern char DAT_00713d58[];
extern char DAT_00713d5c[];
extern char DAT_00713d60[];
extern int mouse_is_inside();

int FUN_0040ac00(void)
{
#pragma pack(push, 1)
    struct {
        int i;
        int old_mouse_y;
        int old_mouse_x;
    } _f;
#pragma pack(pop)

    _f.old_mouse_x = mouse_x;
    _f.old_mouse_y = mouse_y;
    for (_f.i = 0; _f.i < 0xf; _f.i++) {
        if (*(int *)(DAT_00713d50 + _f.i * 0x14) == 0 && *(int *)(DAT_00713d54 + _f.i * 0x14) == 0) {
            return 0x270f;
        }
        if ((char)mouse_is_inside(*(int *)(DAT_00713d50 + _f.i * 0x14), *(int *)(DAT_00713d54 + _f.i * 0x14), *(int *)(DAT_00713d58 + _f.i * 0x14), *(int *)(DAT_00713d5c + _f.i * 0x14)) == 1) {
            DAT_006f737c = 0;
            if (DAT_006dc708 == 1 && (DAT_006f7340 + 0) < _f.i) {
                DAT_006f737c = 1;
                DAT_006e89f0 = *(int *)(DAT_00713d60 + _f.i * 0x14);
                return 7;
            }
            else {
                return _f.i;
            }
        }
    }
    return 0x270f;
}
